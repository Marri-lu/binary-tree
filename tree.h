#ifndef BINARY_THREADED_TREE_H
#define BINARY_THREADED_TREE_H

#include <graphviz/gvc.h>
#include "error_codes.h"

typedef struct TreeNode TreeNode;

struct TreeNode {
    unsigned int key;
    unsigned int value;
    TreeNode *parent;
    TreeNode *left;
    TreeNode *right;
    TreeNode *next;
};

typedef struct Tree {
    TreeNode *root;
} Tree;

typedef struct TreeNodeList {
    TreeNode *node1;
    TreeNode *node2;
} TreeNodeList;

TreeNode* create_node(unsigned int key, unsigned int value);
void tree_free(Tree* tree);

Err tree_insert(Tree* tree, TreeNode* new);
Err tree_remove(Tree* tree, unsigned int key, int index);
TreeNode* tree_search(Tree* tree, unsigned int key, unsigned int index);
TreeNodeList* find_most_distants(Tree* tree, unsigned int key);
Err inorder(Tree* tree, unsigned int key1, unsigned int key2);

void add_to_gv(Agraph_t *graph, Agnode_t *gv_parent, TreeNode *node);
void print_tree(TreeNode *node, const char *prefix, bool is_left);
Err tree_load_from_text_file(const char *filename, Tree *tree);

#endif
