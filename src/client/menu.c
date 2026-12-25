#include "../../headers/client.h"
#include "../../headers/utils.h"

static int	login_opt(t_client *c)
{
	int		respCode;
	char	username[MAX_USERNAME];
	char	psswd[MAX_PASSWORD];
	char	line[MAX_LINE];
	t_resp	resp;

	clear_screen();
	ask_field("username", username, MAX_USERNAME);
	ask_field("password", psswd, MAX_PASSWORD);
	sprintf(line, "%s %s %s", CMD_LOGIN, username, psswd);
	respCode = request(c, line, 0, &resp);
	if (respCode != RET_OK)
		return (respCode);
	if (resp.ok)
	{
		strcpy(c->username, username);
		if (strcmp(resp.first, RESP_OK " " ROLE_ADMIN) == 0)
			c->role = R_ADMIN;
		else
			c->role = R_USER;
	}
	else
	{
		print_error(&resp);
		wait_enter();
		bzero(line, MAX_LINE);
		resp_code(&resp, line, MAX_LINE);
		if (strcmp(line, ERR_TOO_MANY_ATTEMPTS) == 0)
			return (RET_END);
	}
	free_resp(&resp);
	return (respCode);
}


static int	logout_opt(t_client *c)
{
	int		respCode;
	t_resp	resp;

	respCode = request(c, CMD_LOGOUT, 0, &resp);
	if (respCode != RET_OK)
		return (respCode);
	if (resp.ok)
	{
		c->role = R_GUEST;
		bzero(c->username, MAX_USERNAME);
	}
	else
	{
		print_error(&resp);
		sleep(2);
	}
	return (free_resp(&resp), respCode);
}


static int	quit_opt(t_client *c)
{
	int	respCode;
	t_resp	resp;

	respCode = request(c, CMD_QUIT, 0, &resp);
	if (respCode == RET_OK)
	{
		if (resp.ok)
		{
			clear_screen();
			print_banner(BYE_PATH);
			return (free_resp(&resp), RET_END);
		}
	}
	return (free_resp(&resp), RET_LOST);
}

static int	book_opt(t_client *c)
{
	int		ret;
	char	station[10];
	char	date[DATE_LEN];
	char	from[TIME_LEN];
	char	to[TIME_LEN];
	char	line[MAX_LINE];
	t_resp	resp;

	clear_screen();
	printf("Si accettano prenotazioni con durata minima 30 minuti, massima 4 ore, a multipli di 30 minuti.\n");
	printf("Orari di apertura (10:00 - 23:00)\n");
	// disegno postazioni in alto, se esistono
	ret = request(c, CMD_STATIONS, 1, &resp);
	if (ret != RET_OK)
		return (free_resp(&resp), ret);
	if (resp.ok)
		print_stations(&resp);
	free_resp(&resp);
	
	ret = ask_field("Quale postazione vuoi prenotare? (specifica il suo id)", station, 10);
	ret = ask_date("In quale giorno? (GG-MM-AA)", date);
	ret = ask_time("Dalle ore (HH:MM)", from);
	ret = ask_time("Alle ore (HH:MM)", to);
	if (ret != RET_OK)
		return (RET_OK);
	sprintf(line, "%s %s %s %s %s", CMD_BOOK, station, date, from, to);
	ret = request(c, line, 0, &resp);
	if (ret != RET_OK)
		return (free_resp(&resp), ret);
	if (resp.ok)
		printf("Prenotazione effettuata, in attesa di essere accettata da un admin!\n");
	else
		print_error(&resp);
	wait_enter();
	return (free_resp(&resp), ret);
}

static int	stations_opt(t_client *c)
{
	int		ret;
	t_resp	resp;	

	clear_screen();
	ret = request(c, CMD_STATIONS, 1, &resp);
	if (ret != RET_OK)
		return (free_resp(&resp), ret);
	if (resp.ok)
		print_stations(&resp);
	else
		print_error(&resp);
	wait_enter();
	return (free_resp(&resp), ret);
}

static int	my_all_opt(t_client *c, int is_all)
{
	int		ret;
	t_resp	resp;
	char	line[MAX_LINE];
	const char	*voci[3] = {"SI", "NO"};
	int		opt = 1;
	const char	*cmd;

	clear_screen();
	if (is_all)
		cmd = CMD_ALL;
	else
		cmd = CMD_MY;
	opt = run_menu("BOOKINGS ESISTENTI\nVuoi applicare dei filtri di ricerca?", voci, 2);
	strcpy(line, cmd);
	if (opt == 0)
		ask_filters(is_all, &line[strlen(line)]);
	ret = request(c, line, 1, &resp);
	if (ret != RET_OK)
		return (free_resp(&resp), ret);
	if (resp.ok)
		print_bookings(&resp);
	else
		print_error(&resp);
	wait_enter();
	return (free_resp(&resp), ret);
}

static int	approve_opt(t_client *c)
{
	int		ret;
	int		id;
	char	line[MAX_LINE];
	t_resp	resp;

	clear_screen();
	display_bookings(c, CMD_ALL, NULL, 0);

	id = -1;
	ret = ask_id("ID della prenotazione da approvare", &id);
	sprintf(line, "%s %d", CMD_APPROVE, id);
	ret = request(c, line, 0, &resp);
	if (ret != RET_OK)
		return (free_resp(&resp), ret);
	if (resp.ok)
		printf("Prenotazione approvata con successo!\n");
	else
		print_error(&resp);
	wait_enter();
	return (free_resp(&resp), ret);
}

static int	set_opt(t_client *c)
{
	int			ret;
	int			id;
	const char	*status;
	char		line[MAX_LINE];
	t_resp		resp;

	id = -1;
	status = "PENDING";
	clear_screen();
	display_bookings(c, CMD_ALL, NULL, 0);

	ret = ask_id("ID della prenotazione", &id);
	ret = ask_status("Nuovo stato (pending, approved, rejected)", &status);
	sprintf(line, "%s %d %s", CMD_SET, id, status);
	ret = request(c, line, 0, &resp);
	if (ret != RET_OK)
		return (free_resp(&resp), ret);
	if (resp.ok)
		printf("Stato della prenotazione aggiornato con successo!\n");
	else
		print_error(&resp);
	wait_enter();
	return (free_resp(&resp), ret);
}

static int	conflicts_opt(t_client *c)
{
	int		ret;
	t_resp	resp;

	clear_screen();
	ret = request(c, CMD_CONFLICTS, 1, &resp);
	if (ret != RET_OK)
		return (free_resp(&resp), ret);
	if (resp.ok)
		print_conflicts(c, &resp);
	else
		print_error(&resp);
	wait_enter();
	return (free_resp(&resp), ret);
}

int	menu(t_client *c)
{
	int	ret;

	ret = -1;
	switch (c->role)
	{
		case R_GUEST:
			ret = guest_menu(c);
			break;
		case R_USER:
			ret = user_menu(c);
			break;
		case R_ADMIN:
			ret = admin_menu(c);
			break;
		default:
			break;
	}
	if (ret != RET_OK)
		return (ret);
	return (menu(c));
}

int	guest_menu(t_client *c)
{
	const char	*voci[2] = {"LOGIN", "QUIT"};
	int		choice;

	choice = run_menu("AUTENTICATI", voci, 2);
	switch (choice)
	{
		case 0:
			return login_opt(c);
		case 1:
			return quit_opt(c);
		default:
			return -1;
	}
}

int	user_menu(t_client *c)
{
	const char	*voci[6] = {"BOOK A STATION", "SEE STATIONS", "MY BOOKINGS", "LOGOUT", "QUIT"};
	int		choice;

	choice = run_menu("MENU PRINCIPALE", voci, 5);
	switch (choice)
	{
	case 0:
		return (book_opt(c));
	case 1:
		return (stations_opt(c));
	case 2:
		return (my_all_opt(c, 0));
	case 3:
		return (logout_opt(c));
	case 4:
		return (quit_opt(c));
	default:
		return (-1);
	}
}

int	admin_menu(t_client *c)
{
	const char	*voci[9] = {"BOOK A STATION", "SEE STATIONS", "MY BOOKINGS",
		"SEE ALL BOOKINGS", "APPROVE A BOOKING", "SET BOOKING STATE",
		"SEE BOOKING CONFLICTS", "LOGOUT", "QUIT"};

	int			choice;
	choice = run_menu("LAN - CENTER", voci, 9);
		switch (choice)
	{
	case 0:
		return (book_opt(c));
	case 1:
		return (stations_opt(c));
	case 2:
		return (my_all_opt(c, 0));
	case 3:
		return (my_all_opt(c, 1));
	case 4:
		return (approve_opt(c));
	case 5:
		return (set_opt(c));
	case 6:
		return (conflicts_opt(c));
	case 7:
		return (logout_opt(c));
	case 8:
		return (quit_opt(c));
	default:
		return (-1);
	}
}
