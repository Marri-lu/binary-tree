#include <stdio.h>
#include <stdlib.h>
#include "tree.h"
#include "error_codes.h"
#include "input.h"
#include <readline/readline.h>

Err ui_tree_search(Tree *tree) {
    unsigned int key;
    printf("Введите ключ по которому будем искать: ");
    Err err = input_int(&key);
    
    if (err) {
        return ERR_EOF;
    }

    int index;
    printf("Input elem index: ");
    err = input_int(&index);

    if (err) return ERR_EOF;

    TreeNode *node = tree_search(tree, key, index);

    if (!node) {
        printf("Ничего не найдено\n");
        return ERR_NO_NODE;
    }
    printf("Найден элемент. Key: %u, value: %u\n", node->key, node->value);
    return ERR_OK;
}

Err ui_find_most_distants(Tree *tree) {
    printf("Введите ключ для сравнения: ");
    unsigned int key = 0;
    int err = input_int(&key);

    if (err) {
        return err;
    }

    TreeNodeList *list = find_most_distants(tree, key);
    if (!list) {
        printf("Дерево пустое!");
        return ERR_NO_NODE;
    }

    if (list->node1) {
        printf("Key1 max distant: %u\n", list->node1->key);
    }
    if (list->node2) {
        printf("Key2 max distant: %u\n", list->node2->key);
    }
    free(list);
    return ERR_OK;
}

Err ui_tree_remove(Tree *tree) {
    unsigned int key;
    printf("Введите ключ который нужно удалить: ");
    Err err = input_int(&key);
    
    if (err) {
        return ERR_EOF;
    }

    int index;
    printf("Input elem index: ");
    err = input_int(&index);

    if (err) return ERR_EOF;
    
    err = tree_remove(tree, key, index);
    if (err) {
        printf("No element\n");
        return ERR_NO_NODE;
    }
    return ERR_OK;
}

Err ui_tree_insert(Tree *tree) {
    unsigned int key;
    printf("Введите ключ который нужно вставить: ");
    Err err = input_int(&key);
    
    if (err) {
        return ERR_EOF;
    }
    int value;
    printf("Input elem value to insert: ");
    err = input_int(&value);

    if (err) return ERR_EOF;
    
    TreeNode *node = create_node(key, value);
    if (!node) {
        return ERR_MEM;
    }

    err = tree_insert(tree, node);
    if (err) return err;

    return ERR_OK;
}

Err ui_inorder(Tree *tree) {
    unsigned int key1;
    printf("Введите 1 границу диапазона: ");
    Err err = input_int(&key1);
    if (err) return ERR_EOF;

    int key2;
    printf("Введите 2 границу диапазона: ");
    err = input_int(&key2);
    if (err) return ERR_EOF;

    err = inorder(tree, key1, key2);
    if (err == ERR_EMPTY_TREE) {
        printf("Дерево пустое!\n");
        return err;
    }
    return ERR_OK;
}

void save_tree_as_dot(Tree *tree) {

    Agraph_t *graph = agopen("BST", Agundirected, NULL);
    add_to_gv(graph, NULL, tree->root);

    GVC_t *gvc = gvContext();
    gvLayout(gvc, graph, "dot");
    gvRenderFilename(gvc, graph, "png", "bst.png");

    gvFreeLayout(gvc, graph);
    agclose(graph);
    gvFreeContext(gvc);
}

Tree* ui_tree_load_from_file() {
    Tree *new_tree = (Tree *)malloc(sizeof(Tree));
    new_tree->root = NULL;

    if (!new_tree) {
        printf("Memory allocation failed\n");
        return NULL;
    }

    char *filename = readline("Input filename: ");
    if (!filename) {
        free(new_tree);
        printf("Memory allocation failed\n");
        return NULL;
    }

    Err err = tree_load_from_text_file(filename, new_tree);
    free(filename);

    if (err == ERR_OK) {
        printf("Tree successfully loaded from file\n");
        return new_tree;
    } else {
        printf("Error loading tree from file\n");
        tree_free(new_tree);
        free(new_tree);
        return NULL;
    }
}
