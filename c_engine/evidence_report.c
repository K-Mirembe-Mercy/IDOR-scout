
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_ENDPOINT_LENGTH 512
#define MAX_DESCRIPTION_LENGTH 512
#define MAX_REPORT_LENGTH 2048

typedef struct {
    char endpoint[MAX_ENDPOINT_LENGTH];
    int owner_status;
    int test_status;
    char risk_level[16];
    char description[MAX_DESCRIPTION_LENGTH];
    int suspicious;
} EvidenceRecord;

int create_evidence_report(
    const EvidenceRecord *record,
    char *output,
    size_t output_size
)
{
    if (record == NULL || output == NULL || output_size == 0)
        return -1;

    const char *risk = record->risk_level[0]
        ? record->risk_level
        : "UNASSESSED";

    int written = snprintf(
        output,
        output_size,
        "{\n"
        "  \"endpoint\": \"%s\",\n"
        "  \"owner_status\": %d,\n"
        "  \"test_status\": %d,\n"
        "  \"risk_level\": \"%s\",\n"
        "  \"suspicious\": %s,\n"
        "  \"description\": \"%s\"\n"
        "}\n",
        record->endpoint,
        record->owner_status,
        record->test_status,
        risk,
        record->suspicious ? "true" : "false",
        record->description
    );

    if (written < 0 || (size_t)written >= output_size)
        return -1;

    return written;
}

void print_evidence_report(const EvidenceRecord *record)
{
    if (record == NULL)
        return;

    printf("\n========== IDOR EVIDENCE ==========\n");
    printf("Endpoint: %s\n", record->endpoint);
    printf("Owner HTTP status: %d\n", record->owner_status);
    printf("Test HTTP status: %d\n", record->test_status);
    printf("Risk: %s\n", record->risk_level);
    printf("Suspicious: %s\n",
           record->suspicious ? "Yes" : "No");
    printf("Description: %s\n", record->description);
    printf("===================================\n");
}
