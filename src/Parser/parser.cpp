#include <stdio.h>
#include <stdlib.h>

int get_g(const char*);
int get_e();
int get_t();
int get_p();
int get_n();

const char* s = "";
int p = 0;

int main() {

    const char* str = "(10*2+5*(20*(1+1)*4+100)+1)$";

    int res = get_g(str);

    printf("res = %d\n", res);
}


int get_g(const char* str) {

    s = str;
    p = 0;
    int val = get_e();
    if (s[p] != '$') {abort();}
    p++;

    return val;

}


int get_n() {

    int val = 0;
    while ('0' <= s[p] && s[p] < '9') {

        val = 10 * val + s[p] - '0';
        p++;
    }

    return val;
}


int get_e() {

    int val = get_t();

    while(s[p] == '+') { //dobavit -

        int op = s[p];
        p++;
        int val2 = get_t();
        if (op == '+') val = val + val2;
        // сделать -
    }
//сделать сдвиг
    return val;
}


int get_t() {

    int val = get_p();

    while(s[p] == '*') { // dobavit /

        int op = s[p];
        p++;
        int val2 = get_p();
        if (op == '*') val = val * val2;
        // сделать -
    }
//сделать сдвиг
    return val;
}


int get_p() {

    int val = 0;

    if (s[p] == '(') {

        p++;
        val = get_e();
        //dobavit proverku )
        p++;
        return val;
    }
    else {

        val = get_n();
        return val;
    }
}
