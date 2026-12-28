
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

typedef struct {
    int status_code;
    long content_length;
} HttpResponse;

static int parse_number(const char *value, long *result) {
    char *end;
    errno = 0;

    long parsed = strtol(value, &end, 10);

    if (errno != 0 || end == value || *end != '\0') {
        return 0;
    }

    *result = parsed;
    return 1;
}

static void analyze_responses(
    const HttpResponse *control,
    const HttpResponse *test
) {
    long size_difference =
        test->content_length - control->content_length;

    int status_matches =
        control->status_code == test->status_code;

    int size_matches =
        control->content_length == test->content_length;

    printf("{\n");
    printf("  \"control_status\": %d,\n", control->status_code);
    printf("  \"test_status\": %d,\n", test->status_code);
    printf("  \"control_bytes\": %ld,\n", control->content_length);
    printf("  \"test_bytes\": %ld,\n", test->content_length);
    printf("  \"status_matches\": %s,\n",
           status_matches ? "true" : "false");
    printf("  \"size_matches\": %s,\n",
           size_matches ? "true" : "false");
    printf("  \"size_difference\": %ld,\n", size_difference);
    printf("  \"metadata_differs\": %s,\n",
           (!status_matches || !size_matches) ? "true" : "false");
    printf("  \"requires_manual_review\": true\n");
    printf("}\n");
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr,
            "Usage: %s <control_status> <control_bytes> "
            "<test_status> <test_bytes>\n",
            argv[0]);
        return 1;
    }

    long control_status, control_bytes;
    long test_status, test_bytes;

    if (!parse_number(argv[1], &control_status) ||
        !parse_number(argv[2], &control_bytes) ||
        !parse_number(argv[3], &test_status) ||
        !parse_number(argv[4], &test_bytes)) {
        fprintf(stderr, "Error: Invalid numeric input.\n");
        return 1;
    }

    if (control_status < 100 || control_status > 599 ||
        test_status < 100 || test_status > 599 ||
        control_bytes < 0 || test_bytes < 0) {
        fprintf(stderr, "Error: Values are outside valid ranges.\n");
        return 1;
    }

    HttpResponse control = {
        (int)control_status, control_bytes
    };

    HttpResponse test = {
        (int)test_status, test_bytes
    };

    analyze_responses(&control, &test);

    return 0;
}
