#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>

void cmd_run(char *cmd, AvlSet *set);

int main(void)
{
    AvlSet *set = avlset_create();
    if (!set)
    {
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }
    char cmd[32];

    int status = EXIT_SUCCESS;
    while (scanf("%31s", cmd) == 1)
    {
        cmd_run(cmd, set);
    }
    avlset_destroy(set);
    return status;
}

void cmd_run(char *cmd, AvlSet *set)
{
    if (!cmd)
        return;
    int32_t x;
    uint32_t k;
    int32_t l, r;
    if (strcmp(cmd, "RANGE_COUNT") == 0 || strcmp(cmd, "RANGE_SUM") == 0 || strcmp(cmd, "DELETE_RANGE") == 0)
    {
        if (scanf("%" SCNd32 "%" SCNd32, &l, &r) != 2)
            return;
    }
    else if (strcmp(cmd, "KTH") == 0)
    {
        if (scanf("%" SCNu32, &k) != 1)
            return;
    }
    else
    {
        if (scanf("%" SCNd32, &x) != 1)
            return;
    }
    int32_t result;

    if (strcmp(cmd, "INSERT") == 0)
    {
        avlset_insert(set, x);
    }

    if (strcmp(cmd, "DELETE") == 0)
    {
        avlset_delete(set, x);
    }

    if (strcmp(cmd, "EXISTS") == 0)
    {
        if (avlset_exists(set, x))
        {
            printf("true\n");
        }
        else
        {
            printf("false\n");
        }
    }

    if (strcmp(cmd, "NEXT") == 0 ||
        strcmp(cmd, "PREV") == 0 ||
        strcmp(cmd, "KTH") == 0)
    {
        bool found = false;
        if (strcmp(cmd, "NEXT") == 0)
            found = avlset_next(set, x, &result);
        else if (strcmp(cmd, "PREV") == 0)
            found = avlset_prev(set, x, &result);
        else
        {
            found = avlset_kth(set, k, &result);
        }

        if (found)
        {
            printf("%" PRId32 "\n", result);
        }
        else
        {
            printf("none\n");
        }
    }

    if (strcmp(cmd, "RANK") == 0)
    {
        printf("%" PRIu32 "\n", avlset_rank(set, x));
    }

    if (strcmp(cmd, "RANGE_COUNT") == 0)
    {
        printf("%" PRIu32 "\n", avlset_range_count(set, l, r));
    }
    if (strcmp(cmd, "RANGE_SUM") == 0)
    {
        printf("%" PRId64 "\n", avlset_range_sum(set, l, r));
    }
    if (strcmp(cmd, "DELETE_RANGE") == 0)
    {
        avlset_delete_range(set, l, r);
    }
}
