#include "../../headers/client.h"
#include <signal.h>

static void	intHandler(int sig);

// uso: ./client [indirizzo-server]
// La sessione termina solo con: QUIT, CTRL-C, CTRL-D (equivale a QUIT),
// troppi login falliti, connessione con il server persa.
int main(int argc, char *argv[]) {
	t_client	client;
	const char	*serverIP;
	int			ret;

	if (argc > 2)
	{
		fprintf(stderr, "Usage: %s [server-ip]\n", argv[0]);
		exit(EXIT_FAILURE);
	}
	serverIP = SERVER_ADDRESS;
	if (argc == 2)
		serverIP = argv[1];

	// se il server cade, scrivere sul socket genera SIGPIPE, che terminerebbe
	// il client senza messaggi: ignorandolo e' send_line a ritornare errore
	signal(SIGPIPE, SIG_IGN);
	signal(SIGINT, intHandler);
	bzero(&client, sizeof(client));
	client.role = R_GUEST;
	client.fd = connect_server(serverIP);
	ret = menu(&client);
	if (ret == RET_LOST)
		perror("Qualcosa è andato storto :(");
	exit(0);
}

// CTRL-C: termina il client. Il socket viene chiuso dal kernel, quindi il
// server riceve NET_CLOSED e chiude la sessione.
static void	intHandler(int sig)
{
	const char	msg[] = "\nClient terminato (SIGINT)\n";

	(void)sig; // silenzio -Wextra
	// solo funzioni async-signal-safe: niente printf o exit
	write_all(STDOUT_FILENO, msg, sizeof(msg) - 1);
	_exit(EXIT_SUCCESS);
}

