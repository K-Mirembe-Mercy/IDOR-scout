
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

typedef struct {
    int status_code;
    const char *content_type;
    const char *body;
    size_t body_length;
} ResponseFingerprint;

typedef struct {
    int same_status;
    int same_content_type;
    int same_body_length;
    int same_body;
    double similarity_score;
} FingerprintComparison;

static uint64_t calculate_hash(const char *data, size_t length)
{
    uint64_t hash = 14695981039346656037ULL;

    if (data == NULL)
        return 0;

    for (size_t i = 0; i < length; i++) {
        hash ^= (unsigned char)data[i];
        hash *= 1099511628211ULL;
    }

    return hash;
}

FingerprintComparison compare_responses(
    const ResponseFingerprint *first,
    const ResponseFingerprint *second
)
{
    FingerprintComparison result = {0};

    if (first == NULL || second == NULL)
        return result;

    result.same_status =
        first->status_code == second->status_code;

    result.same_content_type =
        first->content_type && second->content_type &&
        strcmp(first->content_type, second->content_type) == 0;

    result.same_body_length =
        first->body_length == second->body_length;

    if (first->body && second->body) {
        uint64_t first_hash =
            calculate_hash(first->body, first->body_length);

        uint64_t second_hash =
            calculate_hash(second->body, second->body_length);

        result.same_body =
            first->body_length == second->body_length &&
            first_hash == second_hash;
    }

    int matches = result.same_status +
                  result.same_content_type +
                  result.same_body_length +
                  result.same_body;

    result.similarity_score = matches / 4.0;

    return result;
}

void print_fingerprint_comparison(
    const FingerprintComparison *comparison
)
{
    if (comparison == NULL)
        return;

    printf("Response comparison\n");
    printf("-------------------\n");
    printf("Same status: %s\n",
           comparison->same_status ? "Yes" : "No");
    printf("Same content type: %s\n",
           comparison->same_content_type ? "Yes" : "No");
    printf("Same body length: %s\n",
           comparison->same_body_length ? "Yes" : "No");
    printf("Same body: %s\n",
           comparison->same_body ? "Yes" : "No");
    printf("Similarity score: %.2f\n",
           comparison->similarity_score);
}
