#include "../include/avlset.h"
#include <stdlib.h>
#include <assert.h>

typedef struct AvlNode AvlNode;

struct AvlSet
{
    AvlNode *root;
};

struct AvlNode
{
    int32_t key;
    int64_t sum;
    size_t height;
    size_t size;
    AvlNode *left;
    AvlNode *right;
    AvlNode *parent;
};

static bool avlnode_is_left(const AvlNode *node);

static int64_t avlnode_sum(const AvlNode *node);

static size_t avlnode_height(const AvlNode *node);

static size_t avlnode_size(const AvlNode *node);

static void avlnode_update(AvlNode *node);

static int avlnode_get_balance(const AvlNode *node);

static AvlNode *avlnode_rotate_right(AvlNode *node, AvlSet *set);

static AvlNode *avlnode_rotate_left(AvlNode *node, AvlSet *set);

static AvlNode *avlset_find(const AvlSet *set, int32_t key);

static AvlNode *avlset_min_greater(const AvlSet *set, int32_t key);

static void avlset_rebalance_up(AvlSet *set, AvlNode *node);

static int64_t avlset_sum_less(const AvlSet *set, int32_t key, bool strictly);

AvlSet *avlset_create(void)
{
    return calloc(1, sizeof(AvlSet));
}

void avlset_clear(AvlSet *set)
{
    if (!set)
    {
        return;
    }
    AvlNode *node = set->root;
    AvlNode *parent;
    while (node)
    {
        if (node->left)
        {
            node = node->left;
            continue;
        }
        if (node->right)
        {
            node = node->right;
            continue;
        }

        parent = node->parent;

        if (!parent)
        {
            free(node);
            break;
        }

        if (avlnode_is_left(node))
        {
            parent->left = NULL;
        }
        else
        {
            parent->right = NULL;
        }
        free(node);
        node = parent;
    }
    set->root = NULL;
}

void avlset_destroy(AvlSet *set)
{
    if (!set)
    {
        return;
    }
    avlset_clear(set);
    free(set);
}

void avlset_insert(AvlSet *set, int32_t key)
{
    if (!set)
    {
        return;
    }

    bool will_be_left = false;
    AvlNode *tmp = NULL;
    AvlNode *node = set->root;

    while (node)
    {
        if (key == node->key)
        {
            return;
        }
        tmp = node;
        will_be_left = key < node->key;
        node = will_be_left ? node->left : node->right;
    }

    AvlNode *new_node = calloc(1, sizeof(AvlNode));
    if (!new_node)
    {
        return;
    }

    new_node->key = key;
    new_node->height = 1;
    new_node->size = 1;
    new_node->parent = tmp;

    if (!tmp)
    {
        set->root = new_node;
    }
    else if (will_be_left)
    {
        tmp->left = new_node;
    }
    else
    {
        tmp->right = new_node;
    }

    avlset_rebalance_up(set, new_node);
}

bool avlset_exists(const AvlSet *set, int32_t key)
{
    return avlset_find(set, key);
}

void avlset_delete(AvlSet *set, int32_t key)
{
    if (!set)
    {
        return;
    }
    AvlNode *node = avlset_find(set, key);
    if (!node)
    {
        return;
    }

    while (node->left && node->right)
    {
        if (avlnode_get_balance(node) < 0)
        {
            avlnode_rotate_left(node, set);
        }
        else
        {
            avlnode_rotate_right(node, set);
        }
    }

    AvlNode *child = node->left ? node->left : node->right;
    AvlNode *parent = node->parent;
    if (!parent)
    {
        free(node);
        set->root = child;
        if (child)
        {
            child->parent = parent;
        }
        return;
    }
    if (avlnode_is_left(node))
    {
        parent->left = child;
    }
    else
    {
        parent->right = child;
    }
    if (child)
    {
        child->parent = parent;
    }

    free(node);
    avlset_rebalance_up(set, parent);
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result)
{
    if (!set || !result)
        return false;

    const AvlNode *node = set->root;
    const AvlNode *bigger_node = NULL;
    while (node)
    {
        if (key < node->key)
        {
            bigger_node = node;
            node = node->left;
        }
        else
        {
            node = node->right;
        }
    }
    if (!bigger_node)
        return false;
    *result = bigger_node->key;
    return true;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result)
{
    if (!set || !result)
        return false;

    const AvlNode *node = set->root;
    const AvlNode *smaller_node = NULL;
    while (node)
    {
        if (key > node->key)
        {
            smaller_node = node;
            node = node->right;
        }
        else
        {
            node = node->left;
        }
    }

    if (!smaller_node)

        return false;

    *result = smaller_node->key;
    return true;
}

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result)
{
    if (!set || !result)

        return false;

    AvlNode *node = set->root;
    size_t count;
    while (node)
    {
        count = avlnode_size(node->left);
        if (k == count)
        {
            *result = node->key;
            return true;
        }
        else if (k < count)
        {
            node = node->left;
        }
        else
        {
            node = node->right;
            k -= 1 + count;
        }
    }
    return false;
}

uint32_t avlset_rank(const AvlSet *set, int32_t key)
{
    uint32_t result = 0;
    if (!set)

        return 0;

    AvlNode *node = set->root;
    while (node)
    {
        if (node->key <= key)
        {
            if (node->key != key)
            {
                result++;
            }
            result += avlnode_size(node->left);
            node = node->right;
        }
        else
        {
            node = node->left;
        }
    }
    return result;
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right)
{
    if (left > right)
    {
        return 0;
    }
    return avlset_rank(set, right) - avlset_rank(set, left) + (avlset_exists(set, right) ? 1 : 0);
}

int64_t avlset_range_sum(const AvlSet *set, int32_t left, int32_t right)
{
    if (left > right)
    {
        return 0;
    }

    return avlset_sum_less(set, right, 0) - avlset_sum_less(set, left, 1);
}

void avlset_delete_range(AvlSet *set, int32_t left, int32_t right)
{
    (void)set;
    (void)left;
    (void)right;
    AvlNode *min = avlset_min_greater(set, left);
    avlnode_update(min);
    /* TODO */
}

static bool avlnode_is_left(const AvlNode *node)
{
    assert(node && node->parent);
    return node->key < node->parent->key;
}

static int64_t avlnode_sum(const AvlNode *node)
{
    return !node ? 0 : node->sum;
}

static size_t avlnode_height(const AvlNode *node)
{
    return !node ? 0 : node->height;
}

static size_t avlnode_size(const AvlNode *node)
{
    return !node ? 0 : node->size;
}

static void avlnode_update(AvlNode *node)
{
    if (!node)
    {
        return;
    }
    size_t height_left = avlnode_height(node->left);
    size_t height_right = avlnode_height(node->right);
    node->sum = node->key + avlnode_sum(node->left) + avlnode_sum(node->right);
    node->height = 1 + ((height_left > height_right) ? height_left : height_right);
    node->size = 1 + avlnode_size(node->left) + avlnode_size(node->right);
}

static int avlnode_get_balance(const AvlNode *node)
{
    return !node ? 0 : avlnode_height(node->left) - avlnode_height(node->right);
}

static AvlNode *avlnode_rotate_right(AvlNode *node, AvlSet *set)
{
    if (node == NULL || node->left == NULL)
    {
        return NULL;
    }

    AvlNode *new_node = node->left;
    AvlNode *tmp = new_node->right;
    new_node->parent = node->parent;
    new_node->right = node;
    node->parent = new_node;
    node->left = tmp;
    if (tmp)
    {
        tmp->parent = node;
    }
    if (!new_node->parent)
    {
        set->root = new_node;
    }
    else if (new_node->key < new_node->parent->key)
    {
        new_node->parent->left = new_node;
    }
    else
    {
        new_node->parent->right = new_node;
    }
    avlnode_update(node);
    avlnode_update(new_node);
    return new_node;
}

static AvlNode *avlnode_rotate_left(AvlNode *node, AvlSet *set)
{
    if (!node || !node->right)
    {
        return NULL;
    }
    AvlNode *new_node = node->right;
    AvlNode *tmp = new_node->left;
    new_node->parent = node->parent;
    new_node->left = node;
    node->parent = new_node;
    node->right = tmp;
    if (tmp)
    {
        tmp->parent = node;
    }
    if (!new_node->parent)
    {
        set->root = new_node;
    }
    else if (new_node->key < new_node->parent->key)
    {
        new_node->parent->left = new_node;
    }
    else
    {
        new_node->parent->right = new_node;
    }
    avlnode_update(node);
    avlnode_update(new_node);
    return new_node;
}

static AvlNode *avlset_find(const AvlSet *set, int32_t key)
{
    if (!set)
    {
        return NULL;
    }
    AvlNode *node = set->root;
    while (node)
    {
        if (node->key == key)
        {
            return node;
        }
        node = (key < node->key) ? node->left : node->right;
    }
    return NULL;
}

static AvlNode *avlset_min_greater(const AvlSet *set, int32_t key)
{
    AvlNode *result = NULL;
    if (!set)
    {
        return NULL;
    }
    AvlNode *node = set->root;
    while (node)
    {
        if (node->key == key)
        {
            return node;
        }
        if (node->key < key)
        {
            node = node->right;
            continue;
        }
        result = node;
        node = node->left;
    }
    return result;
}

static void avlset_rebalance_up(AvlSet *set, AvlNode *node)
{
    int balance;
    for (; node != NULL; node = node->parent)
    {
        balance = avlnode_get_balance(node);

        if (balance > 1)
        {
            if (avlnode_get_balance(node->left) < 0)
            {
                node->left = avlnode_rotate_left(node->left, set);
            }

            node = avlnode_rotate_right(node, set);
        }

        else if (balance < -1)
        {
            if (avlnode_get_balance(node->right) > 0)
            {
                node->right = avlnode_rotate_right(node->right, set);
            }
            node = avlnode_rotate_left(node, set);
        }

        else
        {
            avlnode_update(node);
        }
    }
}

static int64_t avlset_sum_less(const AvlSet *set, int32_t key, bool strictly)
{
    int64_t result = 0;
    if (!set)

        return 0;

    AvlNode *node = set->root;
    while (node)
    {
        if (node->key <= key)
        {
            if (!strictly || node->key != key)
            {
                result += node->key;
            }
            result += avlnode_sum(node->left);
            node = node->right;
        }
        else
        {
            node = node->left;
        }
    }
    return result;
}
