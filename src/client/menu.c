#include "./client.h"
#include "../headers/utils.h"

static int	login_opt(t_client *c)
{
	int		respCode;
	char	username[MAX_USERNAME];
	char	psswd[MAX_PASSWORD];
	char	line[MAX_LINE];
	t_resp	resp;
	clear_screen();
	ask_field("username: ", username, MAX_USERNAME);
	ask_field("password: ", psswd, MAX_PASSWORD);
	sprintf(line, "%s %s %s", CMD_LOGIN, username, psswd);
	send_line(c->fd, line);
	respCode = request(c, line, 0, &resp);
	if (respCode == RET_OK)
	{
		if (resp.ok)
		{
			strcpy(c->username, username);
			if (strcmp(resp.first, RESP_OK " " ROLE_ADMIN) == 0)
				c->role = R_ADMIN;
			else
				c->role = R_USER;
		}
		else
			print_error(&resp);
	}
	return (respCode);
}

/*
static int	logout_opt(t_client *c)
{
	int		respCode;
	t_resp	*resp;

	respCode = request(c, CMD_LOGOUT, 0, resp);
	if (respCode == RET_OK)
	{
		if (resp->ok)
		{
			c->role = R_GUEST;
			bzero(c->username, MAX_USERNAME);
		}
		else
			print_error(resp);
	}
	return (respCode);
}
*/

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
			return (RET_END);
		}
	}
	return (RET_LOST);
}

int	start_menu(t_client *c)
{
	int	ret;

	ret = -1;
	switch (c->role)
	{
		case R_GUEST:
			ret = login_menu(c);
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
	return (start_menu(c));
}

int	login_menu(t_client *c)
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
	const char	*voci[5] = {"BOOK A STATION", "SEE STATIONS", "MY BOOKINGS", "LOGOUT", "QUIT"};
	int		choice;

	choice = run_menu("MENU PRINCIPALE", voci, 5);
	(void) c;
	switch (choice)
	{
	case 0:
		// code
		break;
	case 1:
		//
	case 2:
		//
	default:
		break;
	}
	return 0;
}

int	admin_menu(t_client *c)
{
	const char	*voci[9] = {"BOOK A STATION", "SEE STATIONS", "MY BOOKINGS",
		"SEE ALL BOOKINGS", "APPROVE A BOOKING", "SET BOOKING STATE",
		"SEE BOOKING CONFLICTS", "LOGOUT", "QUIT"};

	int		choice;
	choice = run_menu("LAN - CENTER", voci, sizeof(voci));
	switch (choice)
	{
	case 0:
		return quit_opt(c);
	case 1:
		// TODO: implement admin actions.
		break;
	default:
		break;
	}
	return 0;
}

int	my_screen(t_client *c)
{
	(void) c;
	return 0;
}
int stations_screen(t_client *c)
{
	(void) c;
	return 0;
}

int	all_screen(t_client *c)
{
	(void) c;
	return 0;
}
