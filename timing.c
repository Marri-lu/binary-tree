#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "tree.h"
#include <stdbool.h>

unsigned int generate_random_key(unsigned int max) {
    return rand() % max + 1;
}

Tree* generate_tree(int n) {
    Tree *tree = (Tree *)malloc(sizeof(Tree));
    if (!tree) {
        printf("Mem err\n");
        return NULL;
    }
    tree->root = NULL;

    for (int i = 0; i <= n; i++) {
        unsigned int key = generate_random_key(n * 2);
        unsigned int value = rand() % 1000;

        TreeNode *node = create_node(key, value);
        if (!node) {
            tree_free(tree);
            free(tree);
            return NULL;
        }
        Err err = tree_insert(tree, node);
        if (err) {
            printf("Insert err\n");
            free(node);
            tree_free(tree);
            free(tree);
            return NULL;
        }
    }
    return tree;
}

Err time_tree_insert(FILE *file) {
    int n = 100000;
    int m = 10000;

    int step = 250000;
    int max_el = 2500000;

    for (int i = n; i <= max_el; i+=step) {
        double total_time = 0;
        for (int x = 0; x < 10; x++) {
            Tree *tree = generate_tree(i);
            if (!tree) {
                printf("Err generate tree\n");
                return ERR_GENERATE_TREE;
            }

            TreeNode** nodes = malloc(sizeof(TreeNode *) * m);
            if (!nodes) {
                tree_free(tree);
                free(tree);
                printf("Err alloc nodes\n");
                return ERR_MEM;
            }

            for (int k = 0; k < m; k++) {
                unsigned int key = generate_random_key(i * 2);
                unsigned int value = rand() % 1000;

                TreeNode *node = create_node(key, value);
                if (!node) {
                    tree_free(tree);
                    free(tree);
                    printf("Err create node\n");
                    return ERR_CREATE_NODE;
                }
                nodes[k] = node;
            }
            
            Err err = 0;
            clock_t start = clock();
            for (int j = 0; j < m; j++) {
                err = tree_insert(tree, nodes[j]);
            }
            clock_t end = clock();

            if (err) {
                tree_free(tree);
                free(tree);
                printf("Err insert\n");
                return err;
            }
            total_time += (double)(end - start) / CLOCKS_PER_SEC;
            
            tree_free(tree);
            free(tree);
            free(nodes);
        }
        fprintf(file, "%d\t%f\n", i, total_time /10);
    }
    return ERR_OK;
}

Err time_tree_search(FILE *file) {
    int n = 100000;
    int m = 10000;

    int step = 250000;
    int max_el = 2500000;

    for (int i = n; i <= max_el; i += step) {
        double total_time = 0;
        for(int x = 0; x < 10; x++) {
            Tree *tree = generate_tree(i);
            if (!tree) {
                printf("Err generate tree\n");
                return ERR_GENERATE_TREE;
            }

            unsigned int *keys = malloc(sizeof(unsigned int) * m);
            if (!keys) {
                tree_free(tree);
                free(tree);
                printf("Err alloc keys\n");
                return ERR_MEM;
            }

            for (int k = 0; k < m; k++) {
                keys[k] = generate_random_key(i * 2);
            }

            clock_t start = clock();
            for (int j = 0; j < m; j++) {
                TreeNode *node = tree_search(tree, keys[j], 0);
            }
            clock_t end = clock();

            total_time += (double)(end - start) / CLOCKS_PER_SEC;
            
            tree_free(tree);
            free(tree);
            free(keys);
        }
        fprintf(file, "%d\t%f\n", i, total_time / 10);
    }
    return ERR_OK;
}

Err time_tree_remove(FILE *file) {
    int n = 100000;
    int m = 10000;

    int step = 250000;
    int max_el = 2500000;

    for (int i = n; i <= max_el; i += step) {
        double total_time = 0;
        for (int x = 0; x < 10; x++) {
            Tree *tree = generate_tree(i);
            if (!tree) {
                printf("Err generate tree\n");
                return ERR_GENERATE_TREE;
            }

            unsigned int *keys = malloc(sizeof(unsigned int) * m);
            if (!keys) {
                tree_free(tree);
                free(tree);
                printf("Err alloc keys\n");
                return ERR_MEM;
            }

            for (int k = 0; k < m; k++) {
                keys[k] = generate_random_key((i + m) * 2);
                TreeNode *node = create_node(keys[k], rand() % 1000);
                if (!node) {
                    tree_free(tree);
                    free(tree);
                    free(keys);
                    printf("Err create node\n");
                    return ERR_CREATE_NODE;
                }
                if (tree_insert(tree, node)) {
                    tree_free(tree);
                    free(tree);
                    free(keys);
                    printf("Err insert before remove\n");
                    return ERR_INSERT;
                }
            }

            clock_t start = clock();
            for (int j = 0; j < m; j++) {
                Err err = tree_remove(tree, keys[j], 0);
                if (err) {
                    printf("Err remove\n");
                    return err;
                }
            }
            clock_t end = clock();

            total_time += (double)(end - start) / CLOCKS_PER_SEC;

            tree_free(tree);
            free(tree);
            free(keys);
        }
        fprintf(file, "%d\t%f\n", i, total_time / 10);
    }
    return ERR_OK;
}

Err timing_tree() {
    srand(time(NULL)); 

    FILE *insert_file = fopen("insert_times.txt", "w");
    FILE *search_file = fopen("search_times.txt", "w");
    FILE *remove_file = fopen("remove_times.txt", "w");
    
    if (!insert_file || !search_file || !remove_file) {
        printf("Failed to open output files\n");
        return 1;
    }
    fprintf(insert_file, "Elements\tTime(us)\n");
    fprintf(search_file, "Elements\tTime(us)\n");
    fprintf(remove_file, "Elements\tTime(us)\n");

    Err err = time_tree_insert(insert_file);
    if (err) {
        printf("Error time tree insert\n");
        fclose(insert_file);
        fclose(search_file);
        fclose(remove_file);
        return err;
    }
    err = time_tree_search(search_file);
    if (err) {
        printf("Error time tree search\n");
        fclose(insert_file);
        fclose(search_file);
        fclose(remove_file);
        return err;
    }
    err = time_tree_remove(remove_file);
    if (err) {
        printf("Error time tree remove\n");
        fclose(insert_file);
        fclose(search_file);
        fclose(remove_file);
        return err;
    }

    fclose(insert_file);
    fclose(search_file);
    fclose(remove_file);
    
    printf("Timing completed. Results saved to:\n");
    printf("- insert_times.txt\n- search_times.txt\n- remove_times.txt\n");
    
    return ERR_OK;
}
