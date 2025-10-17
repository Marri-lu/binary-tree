#include <stdio.h>
#include <stdlib.h>
#include "tree.h"
#include "error_codes.h"
#include "input.h"
#include <string.h>
#include <graphviz/gvc.h>

TreeNode *tree_search(Tree *tree, unsigned int key, unsigned int index) {
    if (tree == NULL || tree->root == NULL) return NULL;

    TreeNode *current = tree->root;
    int count = 0;

    while (current) {
        if (current->key < key) {
            current = current->right;
        }
        else if (current->key > key) {
            current = current->left;
        }
        else {
            if (index == count) {
                return current;
            }
            count++;
            current = current->right;
        }
    }
    return NULL;
}

void print_tree(TreeNode *node, const char *prefix, bool is_left) {
    if (node == NULL) return;

    printf("%s", prefix);

    if (is_left) {
        printf("├──");
    } else {
        printf("└──");
    }

    printf("%u\n", node->key);

    char new_prefix[256];

    if (is_left) {
        strcpy(new_prefix, prefix);
        strcat(new_prefix, "|   ");
    } else {
        strcpy(new_prefix, prefix);
        strcat(new_prefix, "    ");
    }
    if (node->left != NULL) {
        print_tree(node->left, new_prefix, true);
    }

    if (node->right != NULL) {
        print_tree(node->right, new_prefix, false);
    }
}

TreeNode *find_min_node(Tree *tree) {
    if (!tree || !tree->root) return NULL;

    TreeNode *current = tree->root;

    while(current->left) {
        current = current->left;
    }
    return current;
}

TreeNode* find_max_node(Tree *tree) {
    if (!tree || !tree->root) {
        return NULL;
    }
    TreeNode *current = tree->root;

    while (current->right) {
        current = current->right;
    }
    return current;
}

TreeNodeList* find_most_distants(Tree *tree, unsigned int key) {
    TreeNode *min_node = find_min_node(tree);
    TreeNode *max_node = find_max_node(tree);
    if (!min_node || !max_node) {
        return NULL;
    }
    TreeNodeList *list = (TreeNodeList *)malloc(sizeof(TreeNodeList));
    if (!list) {
        return NULL;
    }

    if (abs(key - max_node->key) > abs(key - min_node->key)) {
        list->node1 = max_node;
        list->node2 = NULL;
    } else if (abs(key - max_node->key) < abs(key - min_node->key)) {
        list->node1 = min_node;
        list->node2 = NULL;
    } else {
        list->node1 = min_node;
        list->node2 = max_node;
    }
    return list;
}

TreeNode* find_prev_in_order(TreeNode *node) {
    if (!node) return NULL;

    if (node->left) {
        TreeNode *current = node->left;
        while (current->right) {
            current = current->right;
        }
        return current;
    }

    TreeNode *parent = node->parent;
    while (parent && node == parent->left) {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

TreeNode* find_next_in_order(TreeNode *node) {
    if (node->right) {
        TreeNode *current = node->right;
        while (current->left) {
            current = current->left;
        }
        return current;
    }

    TreeNode *parent = node->parent;
    while (parent && node == parent->right) {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

Err tree_remove(Tree *tree, unsigned int key, int index) {
    if (!tree || !tree->root) return ERR_EMPTY_TREE;

    TreeNode *to_delete = tree_search(tree, key, index);
    if (!to_delete) return ERR_NO_NODE;

    TreeNode *parent = to_delete->parent;
    TreeNode *successor = NULL;

    if (!to_delete->left || !to_delete->right) {
        TreeNode *prev_in_order = find_prev_in_order(to_delete);
        
        if (prev_in_order) {
            prev_in_order->next = to_delete->next;
        }

        TreeNode *child = NULL;
        if (to_delete->left != NULL) {
            child = to_delete->left;
        }
        else  {
            child = to_delete->right;
        }

        if (!parent) {
            tree->root = child;
        } else if (parent->left == to_delete) {
            parent->left = child;
        } else {
            parent->right = child;
        }

        if (child) {
            child->parent = parent;
        }
        free(to_delete);
    }
    else {
        successor = to_delete->right;
        while (successor->left) {
            successor = successor->left;
        }

        to_delete->key = successor->key;
        to_delete->value = successor->value;

        TreeNode *prev_succ_in_order = find_prev_in_order(successor);
        if (prev_succ_in_order) {
            prev_succ_in_order->next = successor->next;
        }

        TreeNode *succ_parent = successor->parent;
        TreeNode *succ_right = successor->right;

        if (succ_parent->left == successor) {
            succ_parent->left = succ_right;
        } else {
            succ_parent->right = succ_right;
        }

        if (succ_right) {
            succ_right->parent = succ_parent;
        }
        free(successor);
    }
    return ERR_OK;
}

TreeNode* create_node(unsigned int key, unsigned int value) {
    TreeNode *node = (TreeNode *)malloc(sizeof(TreeNode));
    if (!node) {
        return NULL;
    }
    node->key = key;
    node->value = value;
    node->parent = node->left = node->right = node->next = NULL;
    return node;
}

Err tree_insert(Tree *tree, TreeNode *new) {
    if (!tree) return ERR_EMPTY_TREE;

    if (tree->root == NULL) {
        tree->root = new;
        return ERR_OK;
    }
    
    TreeNode *current = tree->root;
    TreeNode *parent = NULL;

    while(current) {
        parent = current;
        if (new->key < current->key) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }
    new->parent = parent;

    if (new->key < parent->key) {
        parent->left = new;
    }
    else {
        parent->right = new;
    }

    TreeNode *prev_in_order = find_prev_in_order(new);

    if (prev_in_order) {
        TreeNode *old_next = prev_in_order->next;
        prev_in_order->next = new;
        new->next = old_next;
    } else {
        new->next = find_next_in_order(new);
    }
    return ERR_OK;
}

void tree_free(Tree *tree) {
    if (!tree || !tree->root) {
        return;
    }

    TreeNode *current = tree->root;
    TreeNode *next = NULL;
    while (current->left != NULL) {
        current = current->left;
    }

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}

Err inorder(Tree *tree, unsigned int key1, unsigned int key2) {
    if (tree == NULL || tree->root == NULL) {
        return ERR_EMPTY_TREE;
    }

    TreeNode *current = find_min_node(tree); 

    while (current != NULL) {
        if ((key1 <= current->key && current->key <= key2) || (key2 <= current->key && current->key <= key1)) {
            printf("key: %u, value: %u\n", current->key, current->value);    
        }
        current = current->next;
    }
    return ERR_OK;
}

void add_to_gv(Agraph_t *graph, Agnode_t *gv_parent, TreeNode *node) {
    if (!node) return;

    char name[64];
    sprintf(name, "%u_%p", node->key, (void *)node);

    Agnode_t *gv_node = agnode(graph, name, 1);

    char label[20];
    sprintf(label, "%u", node->key);
    agsafeset(gv_node, "label", label, "");

    if (gv_parent) {
        Agedge_t *edge = agedge(graph, gv_parent, gv_node, NULL, 1);
        agsafeset(edge, "dir", "none", "");
    }

    add_to_gv(graph, gv_node, node->left);
    add_to_gv(graph, gv_node, node->right);
}

char *read_line_from_file(FILE *file) {
    char buf[81] = {0};
    char *res = NULL;
    int len = 0;
    int n = 0;

    do {
        n = fscanf(file, "%80[^\n]", buf);
        if (n == EOF) {
            if (!res) return NULL;
            break;
        }
        if (n < 0) {
            if (!res) return NULL;
        } else if (n > 0) {
            int chunk_len = strlen(buf);
            char *new_res = realloc(res, len + chunk_len + 1);
            if (!new_res) {
                free(res);
                return NULL;
            }
            res = new_res;
            strcpy(res + len, buf);
            len += chunk_len;
        } else {
            fscanf(file, "%*c");
        }
    } while (n > 0);

    if (len > 0) {
        res[len] = '\0';
    } else {
        res = calloc(1, sizeof(char));
    }
    return res;
}

Err tree_load_from_text_file(const char *filename, Tree *tree) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: failed to open file '%s'\n", filename);
        return ERR_FILE;
    }

    while (1) {
        char *key_str = read_line_from_file(file);
        if (!key_str) {
            break;
        }

        char *endptr1;
        unsigned int key = strtoul(key_str, &endptr1, 10);

        if (*endptr1 != '\0') {
            printf("Error: invalid key '%s'\n", key_str);
            free(key_str);
            fclose(file);
            return ERR_PARSE;
        }
        free(key_str);

        char *value_str = read_line_from_file(file);
        if (!value_str) {
            printf("Error reading value for key %u\n", key);
            fclose(file);
            return ERR_READ;
        }

        char *endptr2;
        unsigned int value = strtoul(value_str, &endptr2, 10);

        if (*endptr2 != '\0') {
            printf("Error: invalid value '%s'\n", value_str);
            free(value_str);
            fclose(file);
            return ERR_PARSE;
        }
        free(value_str);

        TreeNode *node = create_node(key, value);
        if (!node) {
            printf("Memory allocation error\n");
            fclose(file);
            return ERR_MEM;
        }

        Err err = tree_insert(tree, node);
        if (err) {
            printf("Error inserting node with key %u\n", key);
            free(node);
            fclose(file);
            return err;
        }
    }
    fclose(file);
    return ERR_OK;
}

