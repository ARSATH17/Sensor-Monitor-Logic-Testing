#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define MAX_LINE 1024
#define MAX_FIELDS 6

void trim(char *str)
{
    int start = 0;
    int end = (int)strlen(str) - 1;

    while (isspace((unsigned char)str[start]))
        start++;

    while (end >= start && isspace((unsigned char)str[end]))
        end--;

    int i = 0;

    while (start <= end)
        str[i++] = str[start++];

    str[i] = '\0';
}

int split_csv(char *line, char *fields[], int max_fields)
{
    int count = 0;
    char *start = line;

    for (char *p = line; ; p++)
    {
        if (*p == ',' || *p == '\0' || *p == '\n' || *p == '\r')
        {
            if (count >= max_fields)
                return -1;

            fields[count++] = start;

            if (*p == '\0' || *p == '\n' || *p == '\r')
            {
                *p = '\0';
                break;
            }

            *p = '\0';
            start = p + 1;
        }
    }

    return count;
}

int parse_number(const char *text, double *number)
{
    char *end;
    errno = 0;

    if (text == NULL || text[0] == '\0')
        return 0;

    *number = strtod(text, &end);

    if (end == text || errno == ERANGE)
        return 0;

    while (isspace((unsigned char)*end))
        end++;

    if (*end != '\0')
        return 0;

    return 1;
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("Usage: sensor_tester.exe input.csv output.csv\n");
        return 1;
    }

    FILE *input = fopen(argv[1], "r");

    if (input == NULL)
    {
        printf("ERROR: Cannot open input file.\n");
        return 1;
    }

    FILE *output = fopen(argv[2], "w");

    if (output == NULL)
    {
        printf("ERROR: Cannot create output file.\n");
        fclose(input);
        return 1;
    }

    char line[MAX_LINE];
    char *fields[MAX_FIELDS];

    if (fgets(line, sizeof(line), input) == NULL)
    {
        printf("ERROR: Input file is empty.\n");
        fclose(input);
        fclose(output);
        return 1;
    }

    int header_count = split_csv(line, fields, MAX_FIELDS);

    if (header_count != MAX_FIELDS ||
        strcmp(fields[0], "sample_id") != 0 ||
        strcmp(fields[1], "timestamp") != 0 ||
        strcmp(fields[2], "sensor") != 0 ||
        strcmp(fields[3], "value") != 0 ||
        strcmp(fields[4], "threshold") != 0 ||
        strcmp(fields[5], "status") != 0)
    {
        printf("ERROR: Invalid CSV header.\n");
        fclose(input);
        fclose(output);
        return 1;
    }

    fprintf(output,
        "sample_id,timestamp,sensor,value,threshold,status,observed_result\n");

    int total = 0;
    int normal = 0;
    int missing = 0;
    int invalid = 0;
    int out_of_range = 0;

    while (fgets(line, sizeof(line), input) != NULL)
    {
        int count = split_csv(line, fields, MAX_FIELDS);

        if (count != MAX_FIELDS)
        {
            printf("WARNING: Skipping malformed CSV row.\n");
            continue;
        }

        for (int i = 0; i < MAX_FIELDS; i++)
            trim(fields[i]);

        double value, threshold;
        const char *result;

        if (fields[3][0] == '\0')
        {
            result = "MISSING";
            missing++;
        }
        else if (!parse_number(fields[3], &value) ||
                 !parse_number(fields[4], &threshold))
        {
            result = "INVALID";
            invalid++;
        }
        else if (value > threshold)
        {
            result = "OUT_OF_RANGE";
            out_of_range++;
        }
        else
        {
            result = "NORMAL";
            normal++;
        }

        fprintf(output, "%s,%s,%s,%s,%s,%s,%s\n",
            fields[0], fields[1], fields[2],
            fields[3], fields[4], fields[5], result);

        printf("%s -> %s\n", fields[0], result);
        total++;
    }

    printf("\n--- SENSOR TEST SUMMARY ---\n");
    printf("Total records     : %d\n", total);
    printf("Normal            : %d\n", normal);
    printf("Missing           : %d\n", missing);
    printf("Invalid           : %d\n", invalid);
    printf("Out of range      : %d\n", out_of_range);

    fclose(input);
    fclose(output);

    printf("\nTest completed successfully.\n");
    printf("Output saved to: %s\n", argv[2]);

    return 0;
}