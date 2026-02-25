#include <stdio.h>
#include "enigma.h"
#include <ctype.h>
#include <string.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

static exit_t process_rotate_cmd(char *input_cmd, int network_socket);
static exit_t process_encrypt_cmd(char *input_cmd, int network_socket);
static void print_menu(void);

exit_t process_enigma(int network_socket)
{
    exit_t exit_code = OK;
    printf("Подключение к серверу Энигмы установлено.\n");
    print_menu();
    int is_running = 1;
    while (is_running && exit_code == OK)
    {
        printf("> ");
        char input_cmd[INPUT_LEN + 1];
        if (fgets(input_cmd, sizeof(input_cmd), stdin) == NULL)
            exit_code = INVALID_COMMAND;
        else
        {
            input_cmd[strcspn(input_cmd, "\n")] = '\0';

            if (strcmp(input_cmd, "exit") == 0)
                is_running = 0;
            else if (strncmp(input_cmd, "rotate ", ROTATE_LEN + 1) == 0)
                exit_code = process_rotate_cmd(input_cmd, network_socket);
            else if (strncmp(input_cmd, "encrypt ", ENCRYPT_LEN + 1) == 0)
                exit_code = process_encrypt_cmd(input_cmd, network_socket);
            else
                exit_code = INVALID_COMMAND;
        }
    }
    return exit_code;
}

static exit_t process_rotate_cmd(char *input_cmd, int network_socket)
{
    exit_t exit_code = OK;
    int rot1 = 0, rot2 = 0;
    if (sscanf(input_cmd + ROTATE_LEN + 1, "%d %d", &rot1, &rot2) != 2)
        exit_code = INVALID_COMMAND;
    else
    {
        uint8_t cmd = 'R';
        uint8_t r1 = rot1 % ALPHABET_LEN;
        uint8_t r2 = rot2 % ALPHABET_LEN;
        
        ssize_t cmd_byte = send(network_socket, &cmd, 1, 0);
        ssize_t r1_byte = send(network_socket, &r1, 1, 0);
        ssize_t r2_byte = send(network_socket, &r2, 1, 0);
        printf("Успешно отправлено %zu байт\n", cmd_byte + r1_byte + r2_byte);

        uint8_t response;
        ssize_t resp_byte = recv(network_socket, &response, 1, 0);
        printf("Получено %zu байт\n", resp_byte);
        if (response == 1)
            printf("Роторы были повернуты.\n");
        else if (response == 0)
            printf("Ошибка отправки роторов.\n");
        else
            printf("Некорректный ответ.\n");
    }
    return exit_code;
}

static exit_t process_encrypt_cmd(char *input_cmd, int network_socket)
{
    exit_t exit_code = OK;
        char sym;
    if (sscanf(input_cmd + ENCRYPT_LEN + 1, "%c", &sym) != 1)
        exit_code = INVALID_COMMAND;
    else
    {
        uint8_t s = toupper(sym) - 'A';
        uint8_t cmd = 'E';
        
        ssize_t cmd_byte = send(network_socket, &cmd, 1, 0);
        ssize_t sym_byte = send(network_socket, &s, 1, 0);
        printf("Успешно отправлено %zu байт\n", cmd_byte + sym_byte);

        uint8_t response;
        ssize_t resp_byte = recv(network_socket, &response, 1, 0);
        printf("Получено %zu байт\n", resp_byte);
        char res = 'A' + response;
        printf("%c -> %c\n", sym, res);
    }
    return exit_code;
}

static void print_menu(void)
{
    printf("Меню команд:\n");
    printf("exit - выход;\n");
    printf("rotate <num> <num> - поворот роторов;\n");
    printf("encrypt <letter> - шифровка буквы.\n");
    printf("Введите команду:\n");
}
