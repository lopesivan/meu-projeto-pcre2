// Compila um regex com grupos nomeados e extrai as capturas de uma string.
// Ex.: log no formato "2026-08-01 10:30:00 ERROR mensagem"

#define PCRE2_CODE_UNIT_WIDTH 8
#include <pcre2.h>

#include <stdio.h>
#include <string.h>

int main(void)
{
    const char *pattern = "(?<data>\\d{4}-\\d{2}-\\d{2}) (?<hora>\\d{2}:\\d{2}:\\d{2}) "
                           "(?<nivel>\\w+) (?<msg>.+)";
    const char *subject = "2026-08-01 10:30:00 ERROR falha ao conectar no host";

    int error_code;
    PCRE2_SIZE error_offset;

    pcre2_code *regex = pcre2_compile(
        (PCRE2_SPTR)pattern, PCRE2_ZERO_TERMINATED,
        0, &error_code, &error_offset, NULL
    );

    if (regex == NULL)
    {
        PCRE2_UCHAR buffer[256];
        pcre2_get_error_message(error_code, buffer, sizeof(buffer));
        fprintf(stderr, "Erro ao compilar regex (offset %zu): %s\n", error_offset, buffer);
        return 1;
    }

    pcre2_match_data *match_data = pcre2_match_data_create_from_pattern(regex, NULL);

    int rc = pcre2_match(
        regex, (PCRE2_SPTR)subject, strlen(subject),
        0, 0, match_data, NULL
    );

    if (rc < 0)
    {
        fprintf(stderr, "Não houve match (código %d)\n", rc);
        pcre2_match_data_free(match_data);
        pcre2_code_free(regex);
        return 1;
    }

    const char *groups[] = { "data", "hora", "nivel", "msg" };
    for (size_t i = 0; i < sizeof(groups) / sizeof(groups[0]); i++)
    {
        PCRE2_UCHAR *value = NULL;
        PCRE2_SIZE value_len = 0;

        int found = pcre2_substring_get_byname(
            match_data, (PCRE2_SPTR)groups[i], &value, &value_len
        );

        if (found == 0)
        {
            printf("%-6s: %s\n", groups[i], value);
            pcre2_substring_free(value);
        }
    }

    pcre2_match_data_free(match_data);
    pcre2_code_free(regex);

    return 0;
}
