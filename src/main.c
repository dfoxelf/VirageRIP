/* SPDX-License-Identifier: GPL-3.0-only */

#include <pappl/pappl.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    char page[4096];
    char stylesheet[4096];

    if (argc != 2) {
        fprintf(stderr, "Usage: viragerip WEB_DIRECTORY\n");
        return EXIT_FAILURE;
    }

    int page_length = snprintf(page, sizeof(page), "%s/index.html", argv[1]);
    int stylesheet_length = snprintf(stylesheet, sizeof(stylesheet), "%s/virage.css", argv[1]);
    if (page_length < 0 || (size_t)page_length >= sizeof(page) ||
        stylesheet_length < 0 || (size_t)stylesheet_length >= sizeof(stylesheet)) {
        fputs("The web directory path is too long.\n", stderr);
        return EXIT_FAILURE;
    }

    pappl_system_t *system = papplSystemCreate(
        PAPPL_SOPTIONS_NONE, "VirageRIP", 0, NULL, NULL, "-",
        PAPPL_LOGLEVEL_WARN, NULL, false);
    if (system == NULL) {
        fputs("Could not initialize PAPPL.\n", stderr);
        return EXIT_FAILURE;
    }

    if (!papplSystemAddListeners(system, "127.0.0.1")) {
        fputs("Could not start the local PAPPL listener.\n", stderr);
        papplSystemDelete(system);
        return EXIT_FAILURE;
    }

    papplSystemAddResourceFile(system, "/", "text/html", page);
    papplSystemAddResourceFile(system, "/virage.css", "text/css", stylesheet);
    printf("http://127.0.0.1:%d/\n", papplSystemGetHostPort(system));
    fflush(stdout);
    papplSystemRun(system);
    papplSystemDelete(system);
    return EXIT_SUCCESS;
}
