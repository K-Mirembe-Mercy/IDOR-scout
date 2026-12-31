
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stddef.h>

#define MAX_FINDINGS 100
#define MAX_REASON_LENGTH 256

typedef struct {
    int status_code;
    size_t body_size;
    const char *body;
    const char *content_type;
} IDORResponse;

typedef enum {
    RISK_NONE = 0,
    RISK_LOW,
    RISK_MEDIUM,
    RISK_HIGH
} RiskLevel;

typedef struct {
    RiskLevel risk;
    int suspicious;
    char reason[MAX_REASON_LENGTH];
} IDORFinding;

static int contains_access_denial(const char *body)
{
    if (body == NULL)
        return 0;

    const char *terms[] = {
        "unauthorized",
        "forbidden",
        "access denied",
        "not allowed",
        NULL
    };

    char lower[1024];
    size_t i = 0;

    while (body[i] && i < sizeof(lower) - 1) {
        lower[i] = (char)tolower((unsigned char)body[i]);
        i++;
    }
    lower[i] = '\0';

    for (int j = 0; terms[j] != NULL; j++) {
        if (strstr(lower, terms[j]) != NULL)
            return 1;
    }

    return 0;
}

IDORFinding idor_analyze(
    const IDORResponse *owner_response,
    const IDORResponse *other_user_response
)
{
    IDORFinding finding = {
        .risk = RISK_NONE,
        .suspicious = 0,
        .reason = "No suspicious authorization behaviour detected."
    };

    if (!owner_response || !other_user_response) {
        finding.risk = RISK_LOW;
        snprintf(finding.reason, sizeof(finding.reason),
                 "Invalid response data.");
        return finding;
    }

    if (owner_response->status_code < 200 ||
        owner_response->status_code >= 300) {
        snprintf(finding.reason, sizeof(finding.reason),
                 "Owner response was unsuccessful; comparison inconclusive.");
        return finding;
    }

    if (other_user_response->status_code >= 200 &&
        other_user_response->status_code < 300) {

        if (contains_access_denial(other_user_response->body)) {
            snprintf(finding.reason, sizeof(finding.reason),
                     "Response contains access-denial indicators.");
            return finding;
        }

        if (other_user_response->body_size > 0) {
            finding.suspicious = 1;
            finding.risk = RISK_HIGH;

            snprintf(finding.reason, sizeof(finding.reason),
                     "Cross-user request returned a successful response. "
                     "Verify whether protected resource data was exposed.");
        }
    }

    return finding;
}
