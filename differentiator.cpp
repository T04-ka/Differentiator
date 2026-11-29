
#include "differentiator.h"
#include "myformat.cpp"
#include <cfenv>
#include <cstdio>
#include <cstdlib>
#include <cstring>

//---------------------------------------------------------------------------------------------------------------------------------

char* inorder_adjust_to_latex(char* inorder PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

int chrncnt(char* buf, char smpl, size_t size);

int chrncnt(char* buf, char smpl, size_t size) {

    int cnt = 0;

    for (size_t i = 0; i < size; i++){

        if (buf[i] == smpl){

            cnt++;
        }
    }

    return cnt;
}

//---------------------------------------------------------------------------------------------------------------------------------

long long read_file_size(FILE* file);

long long read_file_size(FILE* file){

    struct stat statdata = {};
    int err = fstat(fileno(file), &statdata);

    return (!err) ? statdata.st_size : -2;
}

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* tree_node_create(tree_node_value_t type, tree_node_elem_t value PASS_PREV_DATA) {

    tree_node_t* created_node_ptr = (tree_node_t*) calloc(1, sizeof(tree_node_t));

    ASSERT(created_node_ptr);

    created_node_ptr->type      = type;
    created_node_ptr->value     = value;
    created_node_ptr->left      = NULL;
    created_node_ptr->right     = NULL;
    created_node_ptr->parent    = NULL;

    return created_node_ptr;
}

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* new_node(tree_node_value_t type, tree_node_elem_t value, tree_node_t* left, tree_node_t* right PASS_PREV_DATA) {

    ASSERT(1);

    tree_node_t* new_node = tree_node_create(type, value PASS_CURRENT_LOCATION);

    if (type == TREE_NODE_VALUE_OP) {

        tree_node_link(new_node, left, TREE_NODE_SIDE_LEFT PASS_CURRENT_LOCATION);
        tree_node_link(new_node, right, TREE_NODE_SIDE_RIGHT PASS_CURRENT_LOCATION);
    }

    return new_node;
}

//---------------------------------------------------------------------------------------------------------------------------------

void tree_node_destroy(tree_node_t* tree_node_ptr, bool do_recursively PASS_PREV_DATA) {

    ASSERT(tree_node_ptr != NULL);

    if (do_recursively) {

        if (tree_node_ptr->left != NULL) {

            tree_node_destroy(tree_node_ptr->left, true PASS_CURRENT_LOCATION);
        }

        if (tree_node_ptr->right != NULL) {

            tree_node_destroy(tree_node_ptr->right, true PASS_CURRENT_LOCATION);
        }
    }

    free(tree_node_ptr);
}

//---------------------------------------------------------------------------------------------------------------------------------

void tree_node_link(tree_node_t* parent_node_ptr, tree_node_t* daughter_node_ptr, tree_node_side_t side PASS_PREV_DATA) {

    ASSERT(parent_node_ptr != 0);
    ASSERT(daughter_node_ptr != 0);

    WARNING(daughter_node_ptr->parent == NULL);
    daughter_node_ptr->parent = parent_node_ptr;

    if (side == TREE_NODE_SIDE_LEFT) {

        WARNING(parent_node_ptr->left == NULL);
        parent_node_ptr->left = daughter_node_ptr;
    }
    else {

        WARNING(parent_node_ptr->right == NULL);
        parent_node_ptr->right = daughter_node_ptr;
    }
}

//---------------------------------------------------------------------------------------------------------------------------------

void tree_node_detach(tree_node_t* node_to_detach_ptr PASS_PREV_DATA) {

    ASSERT(node_to_detach_ptr != NULL);

    ASSERT(node_to_detach_ptr->parent != NULL);
    tree_node_t* parent_node_ptr = node_to_detach_ptr->parent;

    WARNING(parent_node_ptr->left == node_to_detach_ptr || parent_node_ptr->right == node_to_detach_ptr);
    if (parent_node_ptr->left == node_to_detach_ptr) {

        parent_node_ptr->left = NULL;
    }
    else if (parent_node_ptr->right == node_to_detach_ptr) {

        parent_node_ptr->right = NULL;
    }
}

//---------------------------------------------------------------------------------------------------------------------------------

void tree_node_value_change(tree_node_t* tree_node_ptr, tree_node_elem_t new_value PASS_PREV_DATA) {

    ASSERT(tree_node_ptr);

    tree_node_ptr->value = new_value;
}

//---------------------------------------------------------------------------------------------------------------------------------

unsigned tree_depth_search(tree_node_t* tree_node_ptr, unsigned current_rank PASS_PREV_DATA) {

    ASSERT(tree_node_ptr);

    unsigned right_max_rank = current_rank;
    unsigned left_max_rank  = current_rank;

    if (tree_node_ptr->left != NULL) {

        left_max_rank = tree_depth_search(tree_node_ptr->left, current_rank + 1 PASS_CURRENT_LOCATION);
    }

    if (tree_node_ptr->right != NULL) {

        right_max_rank = tree_depth_search(tree_node_ptr->right, current_rank + 1 PASS_CURRENT_LOCATION);
    }

    return MAX(right_max_rank, left_max_rank);
}

//---------------------------------------------------------------------------------------------------------------------------------

void tree_dump_in_html(tree_node_t* tree_root_ptr, FILE* html_file, const char* png_name, tree_node_t* highlighted_node_ptr PASS_PREV_DATA) {

    ASSERT(tree_root_ptr != NULL);
    WARNING(tree_root_ptr->parent == NULL);

    fprintf(html_file, "<!DOCTYPE html>\n");
    fprintf(html_file, "<html>\n");
    fprintf(html_file, "<head>\n");
    fprintf(html_file, "    <meta charset=\"US-ASCII\">\n");
    fprintf(html_file, "    <title>LIST DUMP</title>\n");
    fprintf(html_file, "</head>\n");
    fprintf(html_file, "<body>\n");
    fprintf(html_file, "    <p style=\"font-family: monospace;\">\n        ");

    tree_dump_in_png(tree_root_ptr, png_name, highlighted_node_ptr PASS_CURRENT_LOCATION);

    fprintf(html_file, " DED_LOH\n");
    fprintf(html_file, "    < -- Image insert -- >\n");
    fprintf(html_file, "    <img src=\"%s\" alt=\"graph.png\" style=\"max-width: 100%%; height: auto;\"><br>\n", png_name);

    fprintf(html_file, "\n    </p>\n");
    fprintf(html_file, "</body>\n");
    fprintf(html_file, "</html>\n");

    printf("HTML dump has written succesfully.\n");
}

//---------------------------------------------------------------------------------------------------------------------------------

void tree_nodes_dot_link_recursively(FILE* dot_file, tree_node_t* tree_node_ptr PASS_PREV_DATA);
void tree_nodes_dot_init_recursively(FILE* dot_file, tree_node_t* tree_node_ptr, unsigned rank, tree_node_t* highlighted_node_ptr PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

// TODO: сделать подкраску указываемых индексов

#define WRITE_DOT(FORMAT, ...) fprintf(dot_file, FORMAT, ##__VA_ARGS__)

void tree_dump_dot_file_generate(tree_node_t* tree_root_ptr, const char* dot_file_name, tree_node_t* highlighted_node_ptr PASS_PREV_DATA) {

    ASSERT(tree_root_ptr != NULL);
    WARNING(tree_root_ptr->parent == NULL);

    unsigned depth = tree_depth_search(tree_root_ptr, 0 PASS_CURRENT_LOCATION);

    FILE* dot_file = fopen(dot_file_name, "w");

    WRITE_DOT("digraph G {\n\trankdir=TB\n\tnodesep=0.4\n\tranksep=0.4;\n\tsplines=true;\n\n\tnode [shape=record, style=filled, fillcolor=\"#F4F4F4\", width=3.1, height=1.2, fixedsize=true, fontname=\"Arial\"];\
        \n\n\tsubgraph levels {\n\t\tnode [shape=plaintext, width=0.8, style=filled, fillcolor=none, fontname=\"Arial\", fontcolor=\"#777777\"];\n\n");

    for (unsigned i = 0; i <= depth; i++) {

        WRITE_DOT("\t\tL_%u [label=\"%u\"];\n", i, i);
    }

    WRITE_DOT("\n\t\tL_0 ");
    for (unsigned i = 1; i <= depth; i++) {

        WRITE_DOT("-> L_%u ", i);
    }

    WRITE_DOT("[style=invis];\n\t}\n\n");

    tree_nodes_dot_init_recursively(dot_file, tree_root_ptr, 0, highlighted_node_ptr PASS_CURRENT_LOCATION);

    tree_nodes_dot_link_recursively(dot_file, tree_root_ptr PASS_CURRENT_LOCATION);

    WRITE_DOT("}\n");

    fclose(dot_file);

    printf("DOT file \"%s\" was created succeffully.\n", dot_file_name);
}

//---------------------------------------------------------------------------------------------------------------------------------

void tree_nodes_dot_init_recursively(FILE* dot_file, tree_node_t* tree_node_ptr, unsigned rank, tree_node_t* highlighted_node_ptr PASS_PREV_DATA) {

    ASSERT(tree_node_ptr != NULL);

    WRITE_DOT("\tnode_%p[", tree_node_ptr);
    if (tree_node_ptr == highlighted_node_ptr) {

        WRITE_DOT("style=filled, fillcolor=<yellow>, ");
    }

    if (tree_node_ptr->type == TREE_NODE_VALUE_NUM) {

        WRITE_DOT("label=<{ {%p} | {<b>" __TREE_TYPE_WRITE_PERC__ "</b>} | {%p} | { %p | %p} }>];\n", \
                 tree_node_ptr->parent, tree_node_ptr->value, tree_node_ptr, tree_node_ptr->left, tree_node_ptr->right);
    }
    else if (tree_node_ptr->type == TREE_NODE_VALUE_OP) {

        WRITE_DOT("label=<{ {%p} | {<b>%s</b>} | {%p} | { %p | %p} }>];\n", \
                 tree_node_ptr->parent, OPERATION_NAME_LIST[(int) tree_node_ptr->value], tree_node_ptr, tree_node_ptr->left, tree_node_ptr->right);
    }
    else {

        WRITE_DOT("label=<{ {%p} | {<b>%c</b>} | {%p} | { %p | %p} }>];\n", \
                 tree_node_ptr->parent, (int) tree_node_ptr->value, tree_node_ptr, tree_node_ptr->left, tree_node_ptr->right);
    }
    WRITE_DOT("\t{ rank=same; node_%p; L_%u };\n\n", tree_node_ptr, rank);

    if (tree_node_ptr->left != NULL) {

        tree_nodes_dot_init_recursively(dot_file, tree_node_ptr->left, rank + 1, highlighted_node_ptr PASS_CURRENT_LOCATION);
    }

    if (tree_node_ptr->right != NULL) {

        tree_nodes_dot_init_recursively(dot_file, tree_node_ptr->right, rank + 1, highlighted_node_ptr PASS_CURRENT_LOCATION);
    }
}

//---------------------------------------------------------------------------------------------------------------------------------

void tree_nodes_dot_link_recursively(FILE* dot_file, tree_node_t* tree_node_ptr PASS_PREV_DATA) {

    ASSERT(tree_node_ptr != NULL);

    if (tree_node_ptr->left != NULL) {

        WRITE_DOT("\tnode_%p -> node_%p;\n", tree_node_ptr, tree_node_ptr->left);
        tree_nodes_dot_link_recursively(dot_file, tree_node_ptr->left PASS_CURRENT_LOCATION);
    }

    if (tree_node_ptr->right != NULL) {

        WRITE_DOT("\tnode_%p -> node_%p;\n", tree_node_ptr, tree_node_ptr->right);
        tree_nodes_dot_link_recursively(dot_file, tree_node_ptr->right PASS_CURRENT_LOCATION);
    }
}

//---------------------------------------------------------------------------------------------------------------------------------

#undef WRITE_DOT

//---------------------------------------------------------------------------------------------------------------------------------

void tree_dump_in_png(tree_node_t* tree_root_ptr, const char* png_name, tree_node_t* highlighted_node_ptr PASS_PREV_DATA) {

    ASSERT(tree_root_ptr != NULL);

    FILE* png_f = fopen(png_name, "w");

    tree_dump_dot_file_generate(tree_root_ptr, "yashapidor.dot", highlighted_node_ptr PASS_CURRENT_LOCATION);

    char system_command[MAX_FILENAME_LEN * 2] = "dot -Tpng yashapidor.dot -o ";
    strncat(system_command, png_name, MAX_FILENAME_LEN);
    strcat(system_command, " ; rm yashapidor.dot");

    int errn = system(system_command);
    fclose(png_f);

    if (errn == -1) {

        fprintf(stderr, RED FAT "ERROR: running dot script fault.\n" DEF);
        return;
    }

    printf("PNG dump \"%s\" was created successfully.\n", png_name);

    return;
}

//---------------------------------------------------------------------------------------------------------------------------------
#define LOG(FORMAT, ...) fprintf(latex_file, FORMAT, ##__VA_ARGS__)
void expr_dump_inorder_in_latex(FILE* latex_file, FILE* inorder_file PASS_PREV_DATA) {

    ASSERT(latex_file);
    ASSERT(inorder_file);

    char* inorder = NULL;
    // fscanf(inorder_file, "%ms", &inorder);
    ASSERT(fscanf(inorder_file, "%ms", &inorder) != EOF);
    $s(inorder);

    char* ajusted_inorder = inorder_adjust_to_latex(inorder PASS_CURRENT_LOCATION);

    LOG("\\documentclass{article}\n\\title{j}\n\\begin{document}\n\\section{YASHA PIDORAS}");
    LOG("$%s$\n", ajusted_inorder);
    LOG("\\end{document}");

    free(ajusted_inorder);
    free(inorder);

    $std("Latex writed succesfully.\n");
}

//---------------------------------------------------------------------------------------------------------------------------------

char* inorder_adjust_to_latex(char* inorder PASS_PREV_DATA) {

    ASSERT(inorder);

    size_t inorder_len = strlen(inorder);

    size_t quot = (size_t) chrncnt(inorder, '\"', inorder_len);
    size_t mul = (size_t) chrncnt(inorder, '*', inorder_len);
    size_t div = (size_t) chrncnt(inorder, '/', inorder_len);

    char* ajust_inorder = (char*) calloc(strlen(inorder) + 5 * (mul + div) - quot + 1, 1);
    char* aj_inorder_ptr = ajust_inorder;

    for (char* ptr = inorder; *ptr != '\0'; ptr++) {

        if (*ptr == '\"') {

            continue;
        }

        if (*ptr == '*') {

            sprintf(aj_inorder_ptr, "%s", "\\cdot");
            aj_inorder_ptr += 5;
            continue;
        }

        if (*ptr == '/') {

            sprintf(aj_inorder_ptr, "%s", "\\over");
            aj_inorder_ptr += 5;
            continue;
        }

        *(aj_inorder_ptr++) = *ptr;
    }

    *aj_inorder_ptr = '\0';

    $s(ajust_inorder);

    return ajust_inorder;
}

//---------------------------------------------------------------------------------------------------------------------------------

void expr_dump_latex(const char* latex_f_name, tree_node_t* root_ptr PASS_PREV_DATA) {

    ASSERT(latex_f_name);
    ASSERT(root_ptr);

    char changed_latex_f_name[MAX_FILENAME_LEN + 4] = {};
    strncat(changed_latex_f_name, latex_f_name, MAX_FILENAME_LEN);
    strcat(changed_latex_f_name, ".tex");

    FILE* latex_file = fopen(changed_latex_f_name, "a");

    FILE* temp_inorder_f = fopen("yashadolboeb.txt", "w");
    tree_write_inorder(temp_inorder_f, root_ptr PASS_CURRENT_LOCATION);
    fclose(temp_inorder_f);

    temp_inorder_f = fopen("yashadolboeb.txt", "r");
    expr_dump_inorder_in_latex(latex_file, temp_inorder_f PASS_CURRENT_LOCATION);
    fclose(temp_inorder_f);

    fclose(latex_file);

    system("rm yashadolboeb.txt");

    char system_command[MAX_FILENAME_LEN * 4] = "pdflatex ";
    strncat(system_command, latex_f_name, MAX_FILENAME_LEN);
    strcat(system_command, ".tex; rm ");
    strncat(system_command, latex_f_name, MAX_FILENAME_LEN);
    strcat(system_command, ".aux; rm ");
    strncat(system_command, latex_f_name, MAX_FILENAME_LEN);
    strcat(system_command, ".log;");

    $s(system_command);

    ASSERT(system(system_command) != -1);

}

//---------------------------------------------------------------------------------------------------------------------------------

#define WRITE(FORMAT, ...) fprintf(write_file, FORMAT, ##__VA_ARGS__)

void tree_write_preorder(FILE* write_file, tree_node_t* tree_node_ptr PASS_PREV_DATA) {

    ASSERT(write_file != NULL);
    ASSERT(tree_node_ptr != NULL);

    WRITE("(");

    WRITE("\"" __TREE_TYPE_WRITE_PERC__ "\"", tree_node_ptr->value);

    if (tree_node_ptr->left != NULL) {

        tree_write_preorder(write_file, tree_node_ptr->left PASS_CURRENT_LOCATION);
    }

    if (tree_node_ptr->right != NULL) {

        tree_write_preorder(write_file, tree_node_ptr->right PASS_CURRENT_LOCATION);
    }

    WRITE(")");
}

//---------------------------------------------------------------------------------------------------------------------------------

void tree_write_inorder(FILE* write_file, tree_node_t* tree_node_ptr PASS_PREV_DATA) {

    ASSERT(write_file != NULL);
    ASSERT(tree_node_ptr != NULL);

    WRITE("{");

    if (tree_node_ptr->left != NULL) {

        tree_write_inorder(write_file, tree_node_ptr->left PASS_CURRENT_LOCATION);
    }

    if (tree_node_ptr->type == TREE_NODE_VALUE_NUM) {

        WRITE("\"" __TREE_TYPE_WRITE_PERC__ "\"", tree_node_ptr->value);
    }
    else if (tree_node_ptr->type == TREE_NODE_VALUE_OP) {

        WRITE("\"%s\"", OPERATION_NAME_LIST[(int) tree_node_ptr->value]);
    }
    else if (tree_node_ptr->type == TREE_NODE_VALUE_VAR) {

        WRITE("\"%c\"", (int) tree_node_ptr->value);
    }

    if (tree_node_ptr->right != NULL) {

        tree_write_inorder(write_file, tree_node_ptr->right PASS_CURRENT_LOCATION);
    }

    WRITE("}");
}

//---------------------------------------------------------------------------------------------------------------------------------

void tree_write_postorder(FILE* write_file, tree_node_t* tree_node_ptr PASS_PREV_DATA) {

    ASSERT(write_file != NULL);
    ASSERT(tree_node_ptr != NULL);

    WRITE("(");

    if (tree_node_ptr->left != NULL) {

        tree_write_postorder(write_file, tree_node_ptr->left PASS_CURRENT_LOCATION);
    }

    if (tree_node_ptr->right != NULL) {

        tree_write_postorder(write_file, tree_node_ptr->right PASS_CURRENT_LOCATION);
    }

    WRITE("\"" __TREE_TYPE_WRITE_PERC__ "\"", tree_node_ptr->value);

    WRITE(")");
}

#undef WRITE

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* read_tree(FILE* readfrom_data, tree_order_t read_t PASS_PREV_DATA) {

    ASSERT(readfrom_data != NULL);

    long long readfrom_data_size = read_file_size(readfrom_data);
    ASSERT(readfrom_data_size != -1);

    char* source_data = (char*) calloc((size_t) readfrom_data_size + 1, sizeof(char));
    char* source_data_ptr = source_data;
    fread(source_data, sizeof(char), (size_t) readfrom_data_size, readfrom_data);

    tree_node_t* read_tree = NULL;

    switch (read_t) {

        case TREE_PREORDER:
        {
            read_tree = parse_preorder(&source_data PASS_CURRENT_LOCATION);
            break;
        };

        case TREE_INORDER:
        {
            read_tree = parse_inorder(&source_data PASS_CURRENT_LOCATION);
            break;
        }

        case TREE_POSTORDER:
        {
            read_tree = parse_postorder(&source_data PASS_CURRENT_LOCATION);
            break;
        }

        default: {}
    }

    WARNING(read_tree != NULL);

    free(source_data_ptr);

    return read_tree;
}

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* parse_preorder(char** preorder_data_ptr PASS_PREV_DATA) {

    ASSERT(preorder_data_ptr != NULL);
    // -----recurs
    // read char, shift(1) if "("
    // node* node_ptr = NULL;
    // if char == "(": {
    //      node_ptr = calloc(tree_node_t)
    //      val = scanf("")
    //      shift(scanfed)
    //      node_ptr->val = val;
    //      node_ptr->left = recurs
    //      node_ptr->right = recurs
    //      shift(")")
    // }
    //
    // return node_ptr
    // -----

    char current_char = **preorder_data_ptr;

    tree_node_t* current_tree_node = NULL;

    if (current_char == '(') {

        (*preorder_data_ptr)++;

        current_tree_node = (tree_node_t*) calloc(1, sizeof(tree_node_t));

        tree_node_elem_t value = __TREE_TYPE_INIT__;
        int nread = 1;
        sscanf(*preorder_data_ptr, "\"" __TREE_TYPE_READ_PERC__ "%n[^\"] ", &value, &nread);
        *preorder_data_ptr += nread + 1;
        current_tree_node->value = value;

        current_tree_node->left = parse_preorder(preorder_data_ptr PASS_CURRENT_LOCATION); //SUDA: if left != NULL: left->parent = current
        if (current_tree_node->left != NULL) {

            current_tree_node->left->parent = current_tree_node;
        }

        current_tree_node->right = parse_preorder(preorder_data_ptr PASS_CURRENT_LOCATION);
        if (current_tree_node->right != NULL) {

            current_tree_node->right->parent = current_tree_node;
        }

        (*preorder_data_ptr)++; //VOT SUDA PROVERKA NA ")"
    }

    return current_tree_node;
}

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* parse_inorder(char** preorder_data_ptr PASS_PREV_DATA) {

    ASSERT(preorder_data_ptr != NULL);
    // -----recurs
    // read char, shift(1) if "("
    // node* node_ptr = NULL;
    // if char == "(": {
    //      node_ptr = calloc(tree_node_t)
    //      val = scanf("")
    //      shift(scanfed)
    //      node_ptr->val = val;
    //      node_ptr->left = recurs
    //      node_ptr->right = recurs
    //      shift(")")
    // }
    //
    // return node_ptr
    // -----

    char current_char = **preorder_data_ptr;

    tree_node_t* current_tree_node = NULL;

    if (current_char == '(') {

        (*preorder_data_ptr)++;

        current_tree_node = (tree_node_t*) calloc(1, sizeof(tree_node_t));

        current_tree_node->left = parse_inorder(preorder_data_ptr PASS_CURRENT_LOCATION); //SUDA: if left != NULL: left->parent = current
        if (current_tree_node->left != NULL) {

            current_tree_node->left->parent = current_tree_node;
        }

        tree_node_elem_t value = __TREE_TYPE_INIT__;
        int nread = 1;
        sscanf(*preorder_data_ptr, "\"" __TREE_TYPE_READ_PERC__ "%n[^\"] ", &value, &nread);
        *preorder_data_ptr += nread + 1;
        current_tree_node->value = value;

        current_tree_node->right = parse_inorder(preorder_data_ptr PASS_CURRENT_LOCATION);
        if (current_tree_node->right != NULL) {

            current_tree_node->right->parent = current_tree_node;
        }

        (*preorder_data_ptr)++; //VOT SUDA PROVERKA NA ")"
    }

    return current_tree_node;
}

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* parse_postorder(char** preorder_data_ptr PASS_PREV_DATA) {

    ASSERT(preorder_data_ptr != NULL);
    // -----recurs
    // read char, shift(1) if "("
    // node* node_ptr = NULL;
    // if char == "(": {
    //      node_ptr = calloc(tree_node_t)
    //      val = scanf("")
    //      shift(scanfed)
    //      node_ptr->val = val;
    //      node_ptr->left = recurs
    //      node_ptr->right = recurs
    //      shift(")")
    // }
    //
    // return node_ptr
    // -----

    char current_char = **preorder_data_ptr;

    tree_node_t* current_tree_node = NULL;

    if (current_char == '(') {

        (*preorder_data_ptr)++;

        current_tree_node = (tree_node_t*) calloc(1, sizeof(tree_node_t));

        current_tree_node->left = parse_postorder(preorder_data_ptr PASS_CURRENT_LOCATION); //SUDA: if left != NULL: left->parent = current
        if (current_tree_node->left != NULL) {

            current_tree_node->left->parent = current_tree_node;
        }

        current_tree_node->right = parse_postorder(preorder_data_ptr PASS_CURRENT_LOCATION);
        if (current_tree_node->right != NULL) {

            current_tree_node->right->parent = current_tree_node;
        }

        tree_node_elem_t value = __TREE_TYPE_INIT__;
        int nread = 1;
        sscanf(*preorder_data_ptr, "\"" __TREE_TYPE_READ_PERC__ "%n[^\"] ", &value, &nread);
        *preorder_data_ptr += nread + 1;
        current_tree_node->value = value;

        (*preorder_data_ptr)++;
    }

    return current_tree_node;
}

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* $$(tree_node_t* node) {

    // DUMP

    return node;
}

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* operation_diff(tree_node_t* node PASS_PREV_DATA);

tree_node_t* diff(tree_node_t* node PASS_PREV_DATA) {

    ASSERT(node);

    switch (node->type) {

        case TREE_NODE_VALUE_NUM: {return _NUM(0); break;}
        case TREE_NODE_VALUE_VAR: {return _NUM(1); break;}
        case TREE_NODE_VALUE_OP:  {return operation_diff(node PASS_CURRENT_LOCATION); break;}

        case TREE_ROOT: {}
        default: {}
    }
}

tree_node_t* operation_diff(tree_node_t* node PASS_PREV_DATA) {

    ASSERT(node);
    ASSERT(node->left);

    switch ((tree_node_operation_t) node->value) {

        case TREE_OPERATION_ADD:
        {
            ASSERT(node->right);
            return _ADD(_DL, _DR);
        }

        case TREE_OPERATION_SUB:
        {
           ASSERT(node->right);
           return _SUB(_DL, _DR);
        }

        case TREE_OPERATION_MUL:
        {
            ASSERT(node->right);
            return _ADD(_MUL(_DL, _CR), _MUL(_CL, _DR));
        }

        case TREE_OPERATION_DIV:
        {
            ASSERT(node->right);
            return _DIV(_SUB(_MUL(_DL, _CR), _MUL(_CL, _DR)), _MUL(_CR, _CR));
        }

        // case TREE_OPERATION_SIN:
        // {
        //     // return _SIN(_DL);
        // }

        default: {}
    }
}


tree_node_t* tree_node_copy(tree_node_t* node PASS_PREV_DATA) {

    ASSERT(node);

    tree_node_t* created_node = tree_node_create(node->type, node->value PASS_CURRENT_LOCATION);
    created_node->left = node->left;
    created_node->right = node->right;
    created_node->parent = node->parent;

    return created_node;
}
