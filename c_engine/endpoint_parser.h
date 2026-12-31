
#ifndef ENDPOINT_PARSER_H
#define ENDPOINT_PARSER_H

#include <stddef.h>

#define MAX_ENDPOINT_LENGTH 2048
#define MAX_ID_LENGTH 128

typedef struct {
    char template_url[MAX_ENDPOINT_LENGTH];
    int has_id_placeholder;
} Endpoint;

typedef enum {
    ENDPOINT_OK = 0,
    ENDPOINT_INVALID,
    ENDPOINT_TOO_LONG,
    ENDPOINT_MISSING_ID,
    ENDPOINT_BUFFER_TOO_SMALL
} EndpointStatus;

EndpointStatus endpoint_parse(
    const char *url,
    Endpoint *endpoint
);

EndpointStatus endpoint_build_url(
    const Endpoint *endpoint,
    const char *resource_id,
    char *output,
    size_t output_size
);

#endif
