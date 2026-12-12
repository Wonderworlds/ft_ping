#include "ft_ping.h"

void usage()
{
    ft_printf("Usage\n");
    ft_printf("\tft_ping [options] <destination>\n");
    ft_printf("\n");
    ft_printf("Options:\n");
    ft_printf("\t<destination>      dns name or ip address\n");
    ft_printf("\t-c <count>         stop after <count> replies\n");
    ft_printf("\t-h                 print help and exit\n");
    ft_printf("\t-i <interval>      seconds between sending each packet\n");
    ft_printf("\t-t <ttl>           define time to live\n");
    ft_printf("\t-v                 verbose output\n");
    ft_printf("\n");
    ft_printf("For more details see ping(8).\n");
}

int _error(const char *msg)
{
    ft_fprintf(STDERR_FILENO, "Error: %s\n", msg);
    usage();
    return 1;
}

int validate_args(int argc, char **argv, t_ping *ping)
{
    int index = 1, value = 0, j = 0;
    size_t len;

    if (argc < 2)
        return _error("No arguments provided");

    while (index < argc)
    {
        if (argv[index][0] != '-')
        {
            if (ping->destination == NULL)
                ping->destination = argv[index];
            else
            {
                ft_fprintf(STDERR_FILENO, "Error: Multiple destination arguments provided.\n");
                return 1;
            }
        }
        else
        {
            j = 1;
            len = strlen(argv[index]);
            if (len > 2)
            {
                while (argv[index][j] != '\0')
                {
                    switch (argv[index][j])
                    {
                    case 'h':
                    {
                        usage();
                        return -1;
                    }
                    case 'v':
                    {
                        ping->verbose = 1;
                        break;
                    }

                    default:
                    {
                        ft_fprintf(STDERR_FILENO, "Error: Invalid option '%c'.\n", argv[index][j]);
                        return 1;
                    }
                    }

                    j++;
                }
            }
            else if (len == 2)
            {
                switch (argv[index][j])
                {
                case 'h':
                {
                    usage();
                    return -1;
                }
                case 'v':
                {
                    ping->verbose = 1;
                    break;
                }
                case 'c':
                {
                    value = atoi(argv[++index]);
                    ping->count = value;
                    break;
                }
                case 'i':
                {
                    value = atoi(argv[++index]);
                    ping->interval = value;
                    break;
                }
                case 't':
                {
                    value = atoi(argv[++index]);
                    ping->ttl = value;
                    break;
                }

                default:
                {
                    ft_fprintf(STDERR_FILENO, "Error: Invalid option '%c'.\n", argv[index][j]);
                    return 1;
                }
                }
            }
            else
            {
                ft_fprintf(STDERR_FILENO, "Error: Invalid option '%s'.\n", argv[index]);
                break;
            }
        }
        index++;
    }

    if (ping->destination == NULL)
    {
        ft_fprintf(STDERR_FILENO, "ft_ping: usage error: Destination address required\n");
        return 1;
    }

    if (index == argc)
        return 0;

    return 1;
}

void print_ping_info(const t_ping *ping)
{
    ft_printf("Ping Information:\n");
    ft_printf("Destination: %s\n", ping->destination ? ping->destination : "NULL");
    ft_printf("Count: %d\n", ping->count);
    ft_printf("Interval: %d seconds\n", ping->interval);
    ft_printf("TTL: %d\n", ping->ttl);
    ft_printf("Verbose: %s\n", ping->verbose ? "Enabled" : "Disabled");
}

int main(int argc, char **argv)
{
    t_ping ping = {-1, 1, 64, 0, NULL};
    int validate_result;
    validate_result = validate_args(argc, argv, &ping);
    if (validate_result == 1)
    {
        return 1;
    }
    else if (validate_result == -1)
    {
        return 0; // Help was printed, exit gracefully
    }
    print_ping_info(&ping);

    return 0;
}