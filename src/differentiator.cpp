#include "differentiator.h"
#include "myformat.cpp"
#include <cstdio>
#include <ctype.h>

const char* html_name = "DIFF_LOG.html";
#define __DOUBLE_THRESHOLD__ 0.001

int PNG_IND = 1;

//---------------------------------------------------------------------------------------------------------------------------------

enum bracket_t
{
    OPEN_BRACKET  = 1,
    CLOSE_BRACKET = 2,
};

//---------------------------------------------------------------------------------------------------------------------------------
char* inorder_adjust_to_latex(const char* inorder PASS_PREV_DATA);

char* find_correct_closebracket(char* open_bracket_ptr);

char* find_correct_openbracket(char* open_bracket_ptr, char* string_beginning);

void change_brackets(char* open_bracket_ptr, bracket_t bracket_t, char* string_beginning PASS_PREV_DATA);

int change_function_brackets(char* string, const char* character, size_t n_occurrences);

void change_pm_brackets(char* string PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

size_t chrncnt(char* buf, char smpl, size_t size);

size_t chrncnt(char* buf, char smpl, size_t size) {

    size_t cnt = 0;

    for (size_t i = 0; i < size; i++){

        if (buf[i] == smpl){

            cnt++;
        }
    }

    return cnt;
}

//---------------------------------------------------------------------------------------------------------------------------------

size_t strcnt(const char* buf, const char* sample);

size_t strcnt(const char* buf, const char* sample) {

    size_t cnt = 0;

    for (const char* ptr = buf; ptr != (char*) strlen(sample); ptr = strstr(ptr, sample) + strlen(sample), cnt++) {}

    return cnt - 1;
}

//---------------------------------------------------------------------------------------------------------------------------------

bool is_zerod(double x);

bool is_zerod(double x) {

    return (abs(x) < __DOUBLE_THRESHOLD__);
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

    if (left != NULL) {

        tree_node_link(new_node, left, TREE_NODE_SIDE_LEFT PASS_CURRENT_LOCATION);
    }

    if (right != NULL) {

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

    tree_node_ptr->left = NULL;
    tree_node_ptr->right = NULL;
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

void tree_dump_in_html(tree_node_t* tree_root_ptr, const char* html_file_name, const char* png_name, tree_node_t* highlighted_node_ptr PASS_PREV_DATA) {

    ASSERT(tree_root_ptr != NULL);

    FILE* html_file = fopen(html_file_name, "a");
    ASSERT(html_file);

    fprintf(html_file, "<!DOCTYPE html>\n");
    fprintf(html_file, "<html>\n");
    fprintf(html_file, "<head>\n");
    fprintf(html_file, "    <meta charset=\"US-ASCII\">\n");
    fprintf(html_file, "    <title>%s</title>\n", html_file_name);
    fprintf(html_file, "</head>\n");
    fprintf(html_file, "<body>\n");
    fprintf(html_file, "    <p style=\"font-family: monospace;\">\n        ");

    tree_dump_in_png(tree_root_ptr, png_name, highlighted_node_ptr PASS_CURRENT_LOCATION);

    fprintf(html_file, " %s\n", png_name);
    fprintf(html_file, "    <img src=\"%s\" alt=\"graph.png\" style=\"max-width: 100%%; height: auto;\"><br>\n", png_name);

    fprintf(html_file, "\n    </p>\n");
    fprintf(html_file, "</body>\n");
    fprintf(html_file, "</html>\n");

    fclose(html_file);

    printf("%s dump has written succesfully.\n", html_file_name);
}

//---------------------------------------------------------------------------------------------------------------------------------

void tree_nodes_dot_link_recursively(FILE* dot_file, tree_node_t* tree_node_ptr PASS_PREV_DATA);
void tree_nodes_dot_init_recursively(FILE* dot_file, tree_node_t* tree_node_ptr, unsigned rank, tree_node_t* highlighted_node_ptr PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

// TODO: сделать подкраску указываемых индексов

#define WRITE_DOT(FORMAT, ...) fprintf(dot_file, FORMAT, ##__VA_ARGS__)

void tree_dump_dot_file_generate(tree_node_t* tree_root_ptr, const char* dot_file_name, tree_node_t* highlighted_node_ptr PASS_PREV_DATA) {

    ASSERT(tree_root_ptr != NULL);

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

        WRITE_DOT("label=<{ {%p} | {<b>%s</b>} | {%p} | { %p | %p} }>];\n", \
                 tree_node_ptr->parent, (char*) (size_t) tree_node_ptr->value, tree_node_ptr, tree_node_ptr->left, tree_node_ptr->right);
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
#define NAMECAT char changed_latex_f_name[MAX_FILENAME_LEN + 4] = {}; strncat(changed_latex_f_name, latex_f_name, MAX_FILENAME_LEN); strcat(changed_latex_f_name, ".tex");

int expr_dump_in_latex(const char* latex_f_name, tree_node_t* root_ptr PASS_PREV_DATA) {

    ASSERT(latex_f_name);
    ASSERT(root_ptr);

    log_latex_create(latex_f_name PASS_CURRENT_LOCATION);
    log_latex_dump(latex_f_name, root_ptr PASS_CURRENT_LOCATION);
    int return_val = log_latex_close(latex_f_name PASS_CURRENT_LOCATION);

    return return_val;
}

//---------------------------------------------------------------------------------------------------------------------------------

void log_latex_create(const char* latex_f_name PASS_PREV_DATA) {

    ASSERT(latex_f_name);

    if (!strcmp(latex_f_name, LONG_DUMP_FILE_NAME)) {

        #ifndef LONG_DUMP
        return;
        #endif
    }

    NAMECAT;

    FILE* latex_file = fopen(changed_latex_f_name, "w");

    LOG("\\documentclass{article}\n\\title{%s}\n\\author{YASHAPIDORAS.AI}\n\\date{Dolgoprudni, \\today}\n\\begin{document}\n\\maketitle{}\n", latex_f_name);

    fclose(latex_file);
}

//---------------------------------------------------------------------------------------------------------------------------------

int log_latex_close(const char* latex_f_name PASS_PREV_DATA) {

    ASSERT(latex_f_name);

    if (!strcmp(latex_f_name, LONG_DUMP_FILE_NAME)) {

        #ifndef LONG_DUMP
        return -1;
        #endif
    }

    NAMECAT;

    FILE* latex_file = fopen(changed_latex_f_name, "a");

    LOG("\\end{document}\n");

    fclose(latex_file);

    char system_command[MAX_FILENAME_LEN * 4] = "pdflatex ";
    strncat(system_command, latex_f_name, MAX_FILENAME_LEN);
    strcat(system_command, ".tex >> terminal_log.log; rm ");
    strncat(system_command, latex_f_name, MAX_FILENAME_LEN);
    strcat(system_command, ".aux; rm ");
    strncat(system_command, latex_f_name, MAX_FILENAME_LEN);
    strcat(system_command, ".log;");
    #ifndef DEBUG
    strcat(system_command, "rm terminal_log.log");
    #endif

    int system_run = system(system_command);

    ASSERT(system_run != -1);

    $std("%s.pdf generated succesfully.\n", latex_f_name);

    return system_run;
}

//---------------------------------------------------------------------------------------------------------------------------------

void log_latex_dump(const char* latex_f_name, tree_node_t* root_ptr PASS_PREV_DATA) {

    ASSERT(latex_f_name);
    ASSERT(root_ptr);

    NAMECAT;

    FILE* latex_file = fopen(changed_latex_f_name, "a");

    FILE* temp_inorder_f = fopen("yashadolboeb.txt", "w");
    tree_write_inorder(temp_inorder_f, root_ptr PASS_CURRENT_LOCATION);
    fclose(temp_inorder_f);

    temp_inorder_f = fopen("yashadolboeb.txt", "r");

    char* inorder = NULL;
    ASSERT(fscanf(temp_inorder_f, "%ms", &inorder) != EOF);
    // $s(inorder);

    char* ajusted_inorder = inorder_adjust_to_latex(inorder PASS_CURRENT_LOCATION);

    LOG("\\section{YASHA PIDORAS}\n$%s$\n", ajusted_inorder);

    free(ajusted_inorder);
    free(inorder);

    fclose(temp_inorder_f);
    fclose(latex_file);
    system("rm yashadolboeb.txt");
}

#undef LOG
#undef NAMECAT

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

        WRITE("\"%s\"", (char*) (size_t)tree_node_ptr->value);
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

tree_node_t* $$(tree_node_t* node);

tree_node_t* $$(tree_node_t* node) {

    #ifdef LONG_DUMP
    log_latex_dump(LONG_DUMP_FILE_NAME, node PASS_CURRENT_LOCATION);

    #endif

    return node;
}

//---------------------------------------------------------------------------------------------------------------------------------

char* find_correct_closebracket(char* open_bracket_ptr) {

    if (*open_bracket_ptr != '{' && *open_bracket_ptr != '(') {

        return NULL;
    }

    // open = 1
    // close = 0
    //
    // go on stroke: if { => open++, if } => close++
    // if open == close: retun

    int open = 1, close = 0;

    char* str = open_bracket_ptr + 1;
    for (; *str != '\0'; str++) {

        if (*str == '{' || *str == '(') {

            open ++;
        }

        else if (*str == '}' || *str == ')') {

            close ++;
        }

        if (open == close) {

            break;
        }
    }

    if (*str == '\0') {

        return NULL;
    }

    return str;
}

//---------------------------------------------------------------------------------------------------------------------------------

char* find_correct_openbracket(char* close_bracket_ptr, char* string_beginning) {

    // $s(close_bracket_ptr);
    if (*close_bracket_ptr != '}' && *close_bracket_ptr != ')') {
        // $;
        return NULL;
    }

    // open = 1
    // close = 0
    //
    // go on stroke: if { => open++, if } => close++
    // if open == close: retun

    int open = 0, close = 1;

    char* str = close_bracket_ptr - 1;
    for (; str != string_beginning; str--) {

        if (*str == '{' || *str == '(') {

            open ++;
        }

        else if (*str == '}' || *str == ')') {

            close ++;
        }

        if (open == close) {

            break;
        }
    }

    if (str == string_beginning) return NULL;

    return str;
}

//---------------------------------------------------------------------------------------------------------------------------------
// TODO:  TODO: TODO: !!!! SUKA PODELI TI ETU HUETU NA CHASTI !!!! TODO: TODO: TODO:
/// DONT FORGET TO FREE RETURN VALUE

#define COUNT_STR(OP) size_t OP = strcnt(inorder, #OP); aj_inorder_len += OP;
#define STR_OP_HANDLE(OP)                   \
if (!strncmp(ptr, #OP, strlen("OP"))) {     \
                                            \
    sprintf(aj_inorder_ptr, "\\"#OP);       \
    aj_inorder_ptr += strlen(#OP) + 1;      \
    ptr += strlen(#OP) + 1;                 \
    continue;                               \
}
#define CHNG_F_BRCKTS(F) change_function_brackets(ajust_inorder, #F, F);

char* inorder_adjust_to_latex(const char* inorder_passed PASS_PREV_DATA) {

    ASSERT(inorder_passed);

    char* inorder = strndup(inorder_passed, strlen(inorder_passed));

    size_t inorder_len = strlen(inorder);
    size_t aj_inorder_len = inorder_len;

    size_t quot = chrncnt(inorder, '\"', inorder_len);

    size_t mul = chrncnt(inorder, '*', inorder_len);
    aj_inorder_len += 5 * mul;

    size_t div = chrncnt(inorder, '/', inorder_len);
    aj_inorder_len += 5 * div;

    COUNT_STR(ln);
    // $s(inorder);
    COUNT_STR(exp);
    // $zu(exp);
    COUNT_STR(sin);
    COUNT_STR(cos);
    COUNT_STR(tan);
    COUNT_STR(cot);

    char* ajust_inorder = (char*) calloc(aj_inorder_len + 1, 1);
    char* aj_inorder_ptr = ajust_inorder;

    for (char* ptr = inorder; *ptr != '\0';) {

        if (*ptr == '\"') {

            ptr++;
            continue;
        }

        if (*ptr == '+' || *ptr == '-') {

            // $zu(ptr - inorder);
            // char* open_break = find_correct_openbreak(ptr - 2, inorder);
            // $d(open_break-inorder);
            // $d(open_break-inorder);
            // change_breaks(open_break, OPEN_BREAK, inorder PASS_CURRENT_LOCATION);
        }

        if (*ptr == '*') {

            sprintf(aj_inorder_ptr, "%s", "\\cdot");
            aj_inorder_ptr += 5;
            ptr++;
            continue;
        }

        if (*ptr == '/') {

            sprintf(aj_inorder_ptr, "%s", "\\over");
            aj_inorder_ptr += 5;
            ptr++;
            continue;
        }

        STR_OP_HANDLE(ln);
        STR_OP_HANDLE(exp);
        STR_OP_HANDLE(sin);
        STR_OP_HANDLE(cos);
        STR_OP_HANDLE(tan);
        STR_OP_HANDLE(cot);

        *(aj_inorder_ptr++) = *(ptr++);
    }

    *aj_inorder_ptr = '\0';

    // $s(ajust_inorder);


    CHNG_F_BRCKTS(ln);
    CHNG_F_BRCKTS(exp);
    CHNG_F_BRCKTS(sin);
    CHNG_F_BRCKTS(cos);
    CHNG_F_BRCKTS(tan);
    CHNG_F_BRCKTS(cot);

    change_pm_brackets(ajust_inorder PASS_CURRENT_LOCATION);

    free(inorder);

//     $err(RED);
//     $s(ajust_inorder);
//     $err(DEF);

    return ajust_inorder;
}

#undef COUNT_STR
#undef STR_OP_HANDLE
#undef CHNG_F_BRCKTS

//---------------------------------------------------------------------------------------------------------------------------------

void change_brackets(char* bracket_ptr, bracket_t bracket_t, char* string_beginning PASS_PREV_DATA) {

    ASSERT(bracket_ptr);
    // $err(RED);
    // $p(bracket_ptr);
    // $err(DEF);
    // $s(bracket_ptr);
    // ASSERT(*bracket_ptr == '}' || *bracket_ptr == '{');
    ASSERT(string_beginning);

    char* another_bracket_ptr = (bracket_t == CLOSE_BRACKET) ? find_correct_openbracket(bracket_ptr, string_beginning) : find_correct_closebracket(bracket_ptr);

    ASSERT(another_bracket_ptr);

    *bracket_ptr = (bracket_t == CLOSE_BRACKET) ? ')' : '(';
    *another_bracket_ptr = (bracket_t == CLOSE_BRACKET) ? '(' : ')';
}

//---------------------------------------------------------------------------------------------------------------------------------
// TODO: сделать умную замену скобок, только где надо
int change_function_brackets(char* string, const char* character, size_t n_occurrences) {

    if (!string || !character) return -1;

    size_t chr_len = strlen(character);
    char* chr_ptr = string;

    for (size_t i = 0; i < n_occurrences; i++) {

        chr_ptr = strstr(string, character);
        // 8888sin(sa)
        change_brackets(chr_ptr + chr_len, OPEN_BRACKET, string PASS_CURRENT_LOCATION);

        string += chr_len;
    }

    return 0;
}

//---------------------------------------------------------------------------------------------------------------------------------

void change_pm_brackets(char* string PASS_PREV_DATA) {

    ASSERT(string);

    for (char* ptr = string; *ptr != '\0'; ptr++) {

        if (*ptr != '+' && *ptr != '-') continue;

        if (*ptr == '-' && isdigit(*(ptr + 1))) {

            change_brackets(ptr - 1, OPEN_BRACKET, string PASS_CURRENT_LOCATION);
            continue;
        }

       // $s(ptr - 1);
        char* open = find_correct_openbracket(ptr - 1, string) - 1;
        ASSERT(open);
        // $p(open);
        change_brackets(open, OPEN_BRACKET, string PASS_CURRENT_LOCATION);
    }

    }

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* operation_diff(tree_node_t* node PASS_PREV_DATA);

tree_node_t* diff(tree_node_t* node PASS_PREV_DATA) {

    ASSERT(node);

    switch (node->type) {

        case TREE_NODE_VALUE_NUM: {return $$(_NUM(0)); break;}
        case TREE_NODE_VALUE_VAR: {return $$(_NUM(1)); break;}
        case TREE_NODE_VALUE_OP:  {return $$(operation_diff(node PASS_CURRENT_LOCATION)); break;}

        case TREE_ROOT: ASSERT(0); return NULL;
        default: ASSERT(0); return NULL;
    }
}

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* pow_diff(tree_node_t* node PASS_PREV_DATA);

tree_node_t* operation_diff(tree_node_t* node PASS_PREV_DATA) {

    ASSERT(node);
    ASSERT(node->right);

    tree_node_t* diffed_tree = NULL;

    switch ((tree_node_operation_t) node->value) {

        case TREE_OPERATION_ADD: ASSERT(node->left);  diffed_tree = _ADD(_DL, _DR); break;
        case TREE_OPERATION_SUB: ASSERT(node->left);  diffed_tree = _SUB(_DL, _DR); break;
        case TREE_OPERATION_MUL: ASSERT(node->left);  diffed_tree = _ADD(_MUL(_DL, _CR), _MUL(_CL, _DR)); break;
        case TREE_OPERATION_DIV: ASSERT(node->left);  diffed_tree = _DIV(_SUB(_MUL(_DL, _CR), _MUL(_CL, _DR)), _MUL(_CR, _CR)); break;
        case TREE_OPERATION_POW: ASSERT(node->left);  diffed_tree =  pow_diff(node PASS_CURRENT_LOCATION); break;
        case TREE_OPERATION_LN:  ASSERT(!node->left); diffed_tree = _DIV(_DR, _CR); break;
        case TREE_OPERATION_EXP: ASSERT(!node->left); diffed_tree = _MUL(_EXP(_CR), _DR); break;
        case TREE_OPERATION_SIN: ASSERT(!node->left); diffed_tree = _MUL(_COS(_CR), _DR); break;
        case TREE_OPERATION_COS: ASSERT(!node->left); diffed_tree = _MUL(_MUL(_NUM(-1), _SIN(_CR)), _DR); break;
        case TREE_OPERATION_TAN: ASSERT(!node->left); diffed_tree = _DIV(_DR, _POW(_COS(_CR), _NUM(2))); break;
        case TREE_OPERATION_COT: ASSERT(!node->left); diffed_tree = _MUL(_NUM(-1), _DIV(_DR, _POW(_SIN(_CR), _NUM(2)))); break;

        default: ASSERT(0); return NULL;
    }

    return diffed_tree;
}

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* pow_diff(tree_node_t* node PASS_PREV_DATA) {
    //                                                                   d1           d2
    // (f^g)' = exp(g * ln(f))' = exp(g * ln(f)) * (g * ln(f))' = f^g * (g' * ln(f) + g * f' / f)
    ASSERT(node);

    tree_node_t* diffed_1 = _MUL(_DR, _LN(_CL));
    tree_node_t* diffed_2 = _DIV(_MUL(_CR, _DL), _CL);

    return _MUL(_POW(_CL, _CR), _ADD(diffed_1, diffed_2));
}

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* tree_node_copy(tree_node_t* node PASS_PREV_DATA) {

    ASSERT(node);

    tree_node_t* created_node = tree_node_create(node->type, node->value PASS_CURRENT_LOCATION);

    if (node->left)  created_node->left  = tree_node_copy(node->left  PASS_CURRENT_LOCATION);
    if (node->right) created_node->right = tree_node_copy(node->right PASS_CURRENT_LOCATION);

    return created_node;
}

//---------------------------------------------------------------------------------------------------------------------------------

#define EVAL_LEFT evaluate_tree(node->left, var_value, eval_funcs PASS_CURRENT_LOCATION)
#define EVAL_RIGHT evaluate_tree(node->right, var_value, eval_funcs PASS_CURRENT_LOCATION)
#define IS_EVL_NAN isnan(EVAL_LEFT)
#define IS_EVR_NAN isnan(EVAL_RIGHT)

double evaluate_tree(tree_node_t* node, double var_value, bool eval_funcs PASS_PREV_DATA) {

    ASSERT(node);

    switch (node->type) {

        case TREE_NODE_VALUE_OP:
        switch ((tree_node_operation_t) node->value) {

            case TREE_OPERATION_ADD: return (IS_EVL_NAN || IS_EVR_NAN) ? NAN : EVAL_LEFT + EVAL_RIGHT;
            case TREE_OPERATION_SUB: return (IS_EVL_NAN || IS_EVR_NAN) ? NAN : EVAL_LEFT - EVAL_RIGHT;
            case TREE_OPERATION_MUL: return (IS_EVL_NAN || IS_EVR_NAN) ? NAN : EVAL_LEFT * EVAL_RIGHT;
            case TREE_OPERATION_DIV: return (IS_EVL_NAN || IS_EVR_NAN) ? NAN : EVAL_LEFT / EVAL_RIGHT;
            case TREE_OPERATION_POW: return (IS_EVL_NAN || IS_EVR_NAN) ? NAN : pow(EVAL_LEFT, EVAL_RIGHT);
            case TREE_OPERATION_LN:  return (!eval_funcs || IS_EVR_NAN) ? NAN : log(EVAL_RIGHT);
            case TREE_OPERATION_EXP: return (!eval_funcs || IS_EVR_NAN) ? NAN : exp(EVAL_RIGHT);
            case TREE_OPERATION_SIN: return (!eval_funcs || IS_EVR_NAN) ? NAN : sin(EVAL_RIGHT);
            case TREE_OPERATION_COS: return (!eval_funcs || IS_EVR_NAN) ? NAN : cos(EVAL_RIGHT);
            case TREE_OPERATION_TAN: return (!eval_funcs || IS_EVR_NAN) ? NAN : tan(EVAL_RIGHT);
            case TREE_OPERATION_COT: return (!eval_funcs || IS_EVR_NAN) ? NAN : 1.0 / tan(EVAL_RIGHT);
            default: ASSERT(0);
        }

        case TREE_NODE_VALUE_NUM: return node->value;
        case TREE_NODE_VALUE_VAR: return (isnan(var_value)) ? NAN : var_value;
        case TREE_ROOT: ASSERT(0);
        default: ASSERT(0);
    }
}

#undef EVAL_LEFT
#undef EVAL_RIGHT

//---------------------------------------------------------------------------------------------------------------------------------

int recursive_neutral_nodes_opt(tree_node_t* node PASS_PREV_DATA);

int expr_optimization(tree_node_t* node) {

    if (!node) return -1;

    // в цикле вызываем функцию рекурсивного поиска нейтральных узлов, пока дерево не перестанет меняться
    // for (int temp = 0; (temp = recursive_neutral_nodes_opt(node PASS_CURRENT_LOCATION)) != 0;) {}
    recursive_neutral_nodes_opt(node PASS_CURRENT_LOCATION);
    // int n_changes = 0;
    // do {
    //     n_changes = recursive_neutral_nodes_opt(node PASS_CURRENT_LOCATION);
    // } while (n_changes);

    return 0;

}

#define LEFT node->left
#define RIGHT node->right

double pm_optimization(tree_node_t* node PASS_PREV_DATA);
double mul_optimization(tree_node_t* node PASS_PREV_DATA);
double div_optimization(tree_node_t* node PASS_PREV_DATA);
double func_optimization(tree_node_t* node PASS_PREV_DATA);

//---------------------------------------------------------------------------------------------------------------------------------

int recursive_neutral_nodes_opt(tree_node_t* node PASS_PREV_DATA) {

    ASSERT(node);
    // $p(node);

    int n_changes = 0;

    if (LEFT && LEFT->type == TREE_NODE_VALUE_OP)           n_changes += recursive_neutral_nodes_opt(LEFT PASS_CURRENT_LOCATION);
    if (RIGHT && RIGHT->type == TREE_NODE_VALUE_OP)         n_changes += recursive_neutral_nodes_opt(RIGHT PASS_CURRENT_LOCATION);

    // if (n_changes != 0) return n_changes;
    // if ((RIGHT && RIGHT->type == TREE_NODE_VALUE_OP) || (LEFT && LEFT->type == TREE_NODE_VALUE_OP)) return n_changes;

    if ((tree_node_operation_t) node->value == TREE_OPERATION_ADD || (tree_node_operation_t) node->value == TREE_OPERATION_SUB)
        n_changes += !isnan(pm_optimization(node PASS_CURRENT_LOCATION));
    else if ((tree_node_operation_t) node->value == TREE_OPERATION_MUL) n_changes += !isnan(mul_optimization(node PASS_CURRENT_LOCATION));
    else if ((tree_node_operation_t) node->value == TREE_OPERATION_DIV) n_changes += !isnan(div_optimization(node PASS_CURRENT_LOCATION));

    return n_changes;
}

//---------------------------------------------------------------------------------------------------------------------------------

int DEBUG_PM_OPT_PNG_NAME = 0;

#define EVAL_LEFT      evaluate_tree(LEFT, NAN, false PASS_CURRENT_LOCATION)
#define EVAL_RIGHT     evaluate_tree(RIGHT, NAN, false PASS_CURRENT_LOCATION)
#define IS_LEFT_VAR    (LEFT->type  == TREE_NODE_VALUE_VAR)
#define IS_RIGHT_VAR   (RIGHT->type == TREE_NODE_VALUE_VAR)
#define IS_LEFT_CONST  !IS_EVL_NAN
#define IS_RIGHT_CONST !IS_EVR_NAN
#define IS_LEFT_ZERO   (is_zerod(EVAL_LEFT))
#define IS_RIGHT_ZERO  (is_zerod(EVAL_RIGHT))
#define IS_LEFT_ONE   (is_zerod(EVAL_LEFT - 1))
#define IS_RIGHT_ONE  (is_zerod(EVAL_RIGHT - 1))

void opt_reinit_nodes(tree_node_t* node, tree_node_value_t new_type, double new_value);
tree_node_t* opt_replace_nodes(tree_node_t* node, tree_node_side_t side);

//---------------------------------------------------------------------------------------------------------------------------------

double pm_optimization(tree_node_t* node PASS_PREV_DATA) {

    // $err(RED);
    // $p(node);
    // $err(DEF);
    ASSERT(node);

    //                            левый узел \ правый узел | VAR                        | 0                     | const
    //                            VAR                      | оставлям как есть          | меняем узел на VAR    | оставляем как есть
    //                            0                        | меняем узел на VAR         | меняем на 0           | меняем на конст
    //                            const                    | оставляем как есть         | меняем на const       | меняем +- на конст +- конст

    // меняем узел на () - удаляем 2 ребенка, меняем тип на тип () и значение на значение ()
    ASSERT(LEFT);
    ASSERT(RIGHT);

    #ifdef OPT_LOG
    char png_name[100] = {};
    sprintf(png_name, "pm_opt_%p_%d.png", node, DEBUG_PM_OPT_PNG_NAME++);
    tree_dump_in_html(node, "LOG_OPT.html", png_name, node PASS_CURRENT_LOCATION);
    #endif

    double return_value = NAN;

    if (IS_RIGHT_ZERO)     {node = opt_replace_nodes(node, TREE_NODE_SIDE_LEFT);  return_value = 0;}
    else if (IS_LEFT_ZERO) {node = opt_replace_nodes(node, TREE_NODE_SIDE_RIGHT); return_value = 0;}

    else if (IS_LEFT_CONST && IS_RIGHT_CONST && (tree_node_operation_t) node->value == TREE_OPERATION_ADD)
        {opt_reinit_nodes(node, TREE_NODE_VALUE_NUM, EVAL_LEFT + EVAL_RIGHT); return_value = 0;}
    else if (IS_LEFT_CONST && IS_RIGHT_CONST && (tree_node_operation_t) node->value == TREE_OPERATION_SUB)
        {opt_reinit_nodes(node, TREE_NODE_VALUE_NUM, EVAL_LEFT - EVAL_RIGHT); return_value = 0;}

    #ifdef OPT_LOG
    sprintf(png_name, "pm_opt_after_%p_%d.png", node, DEBUG_PM_OPT_PNG_NAME++);
    tree_dump_in_html(node, "LOG_OPT.html", png_name, node PASS_CURRENT_LOCATION);
    #endif

    return return_value;
}

//---------------------------------------------------------------------------------------------------------------------------------

double mul_optimization(tree_node_t* node PASS_PREV_DATA) {

    ASSERT(node);

    //                            левый узел \ правый узел | VAR                                | 0                     | 1                             | const
    //                            VAR                      | оставлям как есть(сделать степень) | меняем узел на 0      | меняем узел на VAR            | оставляем как есть
    //                            0                        | меняем узел на 0                   | меняем на 0           | меняем узел на 0              | меняем на 0
    //                            1                        | меняем узел на VAR                 | меняем на 0           | меняем узел на 1              | меняем на const
    //                            const                    | оставляем как есть                 | меняем на 0           | меняем узел на const          | меняем узел на конст * конст

    #ifdef OPT_LOG
    char png_name[100] = {};
    sprintf(png_name, "mul_opt_%p_%d.png", node, DEBUG_PM_OPT_PNG_NAME++);
    tree_dump_in_html(node, "LOG_OPT.html", png_name, node PASS_CURRENT_LOCATION);
    #endif

    double return_value = NAN;

    if (IS_LEFT_ZERO || IS_RIGHT_ZERO) {

        $err(GREEN);
        $p(node);
        $err(DEF);

        opt_reinit_nodes(node, TREE_NODE_VALUE_NUM, 0); return_value = 0;}

    else if (IS_LEFT_CONST && IS_RIGHT_CONST) {opt_reinit_nodes(node, TREE_NODE_VALUE_NUM, EVAL_LEFT * EVAL_RIGHT); return_value = 0;}

    else if (IS_LEFT_ONE)  {node = opt_replace_nodes(node, TREE_NODE_SIDE_RIGHT); return_value = 0;}
    else if (IS_RIGHT_ONE) {node = opt_replace_nodes(node, TREE_NODE_SIDE_LEFT); return_value = 0;}
// вот здесь мы ремувнули node, ном нам надо его как то напечатать

    #ifdef OPT_LOG
    sprintf(png_name, "mul_opt_after_%p_%d.png", node, DEBUG_PM_OPT_PNG_NAME++);
    tree_dump_in_html(node, "LOG_OPT.html", png_name, node PASS_CURRENT_LOCATION);
    #endif

    return return_value;
}

//---------------------------------------------------------------------------------------------------------------------------------

double div_optimization(tree_node_t* node PASS_PREV_DATA) {

    ASSERT(node);

        //                            левый узел \ правый узел | VAR                            | 1 (меняем на левый)           | const
        //                            VAR                      | оставлям как есть (сделать 1)  | меняем узел на VAR            | оставляем как есть
        //                            0                        | меняем узел на 0               | меняем узел на 0              | меняем на 0
        //                            1                        | оставляем как есть             | меняем узел на 1              | меняем на const
        //                            const                    | оставляем как есть             | меняем узел на const          | меняем на вычисл если left = right
        #ifdef OPT_LOG
        char png_name[100] = {};
        sprintf(png_name, "mul_opt_%p_%d.png", node, DEBUG_PM_OPT_PNG_NAME++);
        tree_dump_in_html(node, "LOG_OPT.html", png_name, node PASS_CURRENT_LOCATION);
        #endif

        double return_value = NAN;

        if (IS_LEFT_ZERO) {opt_reinit_nodes(node, TREE_NODE_VALUE_NUM, 0); return_value = 0;}
        else if (IS_RIGHT_ONE) {node = opt_replace_nodes(node, TREE_NODE_SIDE_LEFT); return_value = 0;}

        // добавить сокращение дробей

        #ifdef OPT_LOG
        sprintf(png_name, "mul_opt_after_%p_%d.png", node, DEBUG_PM_OPT_PNG_NAME++);
        tree_dump_in_html(node, "LOG_OPT.html", png_name, node PASS_CURRENT_LOCATION);
        #endif

        return return_value;
}

//---------------------------------------------------------------------------------------------------------------------------------

tree_node_t* opt_replace_nodes(tree_node_t* node, tree_node_side_t side) {

    // 1. удаляем ненужное поддерево (!side)
    // 2. реинит текущего узла на узел side
    // 3. node->left = new_node->left, node->right = new_node->right
    // 4. new_node->left->parent = node (и для правого тоже самое) ЕСЛИ НЕ НУЛЬ
    // 5. удаляем new_node

    tree_node_destroy((side == TREE_NODE_SIDE_LEFT) ? node->right : node->left, true PASS_CURRENT_LOCATION);

    tree_node_t* new_node = (side == TREE_NODE_SIDE_LEFT) ? node->left : node->right;

    // opt_reinit_nodes(node, new_node->type, new_node->value);
    node->type = new_node->type;
    node->value = new_node->value;

    node->left = new_node->left;
    node->right = new_node->right;

    if (new_node->left) new_node->left->parent = node;
    if (new_node->right) new_node->right->parent = node;

    tree_node_destroy(new_node, false PASS_CURRENT_LOCATION);

    return node;
}

//---------------------------------------------------------------------------------------------------------------------------------

void opt_reinit_nodes(tree_node_t* node, tree_node_value_t new_type, double new_value) {

    tree_node_destroy(LEFT,  true PASS_CURRENT_LOCATION);
    node->left = NULL;
    tree_node_destroy(RIGHT, true PASS_CURRENT_LOCATION);
    node->right = NULL;

    node->type =  new_type;
    node->value = new_value;
}

//---------------------------------------------------------------------------------------------------------------------------------

void plot_expression(tree_node_t* expr, int domain_start, int domain_end, double step, const char* name) {

    FILE* dataf = fopen("plot_data.txt", "w");

    for (double x = domain_start; x < domain_end; x += step) {

        double y = evaluate_tree(expr, x, true PASS_CURRENT_LOCATION);

        fprintf(dataf, "%lg %lg\n", x, y);
    }

    fclose(dataf);

    FILE* plot = fopen("temp.gp", "w");

    fprintf(plot, "\
    set terminal pdfcairo enhanced font \"Arial, 12\" size 16cm, 10 cm \n\
    set output \"%s\" \n\
    plot \"plot_data.txt\" using 1:2 with linespoints pt 7 ps 0.1 title \"YashaPidoras\" \n\
    set ylabel \"f(x)\" \n \
    set xlabel \"x\" \n \
    set grid \n \
    unset border \n \
    set zeroaxis \n \
    set ytics axis \n \
    set xtics axis \n\
    unset output", name);
    fclose(plot);

    char command[100] = {};

    sprintf(command, "gnuplot -p temp.gp; rm temp.gp; rm plot_data.txt");
    $d(system(command));

}
