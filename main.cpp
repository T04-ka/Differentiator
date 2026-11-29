#include "differentiator.h"
#include "myformat.cpp"
#include <math.h>

// TODO: СДЕЛАТЬ РЕФАКТОРИНГ ЧЕРЕЗ ЮНИОН


// сначала обьявляем все ресурсные переменные нулями
//
// по ходу функции аллоцируем, проверяем что аллоцировано через ифы
//
// в конце проверяем: если переенная ненулевая, то освобождаем


int main() {

    tree_node_t* expr = _ADD(_MUL(_NUM(2), _VAR), _DIV(_NUM(6), _VAR));
    // tree_node_t* expr = _ADD(_MUL(_VAR, _VAR), _NUM(3));

    tree_dump_in_png(expr, "EXPR.png", expr PASS_CURRENT_LOCATION);
    // tree_dump_dot_file_generate(expr, "HUI.dot", expr PASS_CURRENT_LOCATION);

    FILE* inorder_file = fopen("inorder.txt", "w");
    tree_write_inorder(inorder_file, expr PASS_CURRENT_LOCATION);
    fclose(inorder_file);

    expr_dump_latex("EXPR", expr PASS_CURRENT_LOCATION );

    tree_node_t* dif = _DIFF(expr);
    tree_dump_in_png(dif, "DIF.PNG", NULL PASS_CURRENT_LOCATION);
    expr_dump_latex("DIFF", dif PASS_CURRENT_LOCATION);

    tree_node_destroy(expr, true PASS_CURRENT_LOCATION);
    tree_node_destroy(dif, true PASS_CURRENT_LOCATION);
}
