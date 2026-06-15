#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cctype>
#include <iomanip>
#include <algorithm>

using namespace std;

// TOFIX:
// 1. Префикс S у struct, E у Enum
// 2. префикс _ у параметров функций
// 3. наличие фигурных скобок у выражений в одну строку
// 4. PascalCase у переменных, функций

// using namespace std;
// enum class Kind { Num, Var, Op };
// struct Node {
//     Kind kind;
//     char op;     // только для Kind::Op
//     int l, r;    // дети
//     int val;     // значение поддерева
// };

// struct ExpressionTree {
//     vector<Node> t;
//     int xValue = 0;

//     int precedence(char c) const {
//         if (c == '+' || c == '-') return 1;
//         if (c == '*' || c == '/' || c == '%') return 2;
//         if (c == '^') return 3;
//         return 0;
//     }

//     bool isOp(char c) const {
//         return c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^';
//     }

//     int fastPow(int base, int exp) const {
//         long long res = 1;
//         long long b = base;
//         while (exp > 0) {
//             if (exp & 1) res *= b;
//             b *= b;
//             exp >>= 1;
//         }
//         return (int)res;
//     }

//     int apply(char op, int a, int b) const {
//         switch (op) {
//             case '+': return a + b;
//             case '-': return a - b;
//             case '*': return a * b;
//             case '/': return a / b;
//             case '%': return a % b;
//             case '^': return fastPow(a, b);
//         }
//         return 0;
//     }

//     int addNum(int v) {
//         t.push_back({Kind::Num, 0, -1, -1, v});
//         return (int)t.size() - 1;
//     }

//     int addVar() {
//         t.push_back({Kind::Var, 0, -1, -1, xValue});
//         return (int)t.size() - 1;
//     }

//     int addOp(char op, int l, int r) {
//         int v = apply(op, t[l].val, t[r].val);
//         t.push_back({Kind::Op, op, l, r, v});
//         return (int)t.size() - 1;
//     }

//     int build(const string& expr) {
//         vector<int> vals;
//         vector<char> ops;

//         auto reduce = [&]() {
//             char op = ops.back();
//             ops.pop_back();
//             int r = vals.back(); vals.pop_back();
//             int l = vals.back(); vals.pop_back();
//             vals.push_back(addOp(op, l, r));
//         };

//         for (size_t i = 0; i < expr.size(); ) {
//             char c = expr[i];

//             if (isdigit((unsigned char)c)) {
//                 int num = 0;
//                 while (i < expr.size() && isdigit((unsigned char)expr[i])) {
//                     num = num * 10 + (expr[i] - '0');
//                     ++i;
//                 }
//                 vals.push_back(addNum(num));
//             } else if (c == 'x') {
//                 vals.push_back(addVar());
//                 ++i;
//             } else if (isOp(c)) {
//                 // Все операции одинакового приоритета считаются слева направо.
//                 // Поэтому при равном приоритете тоже редуцируем стек.
//                 while (!ops.empty() && precedence(ops.back()) >= precedence(c)) {
//                     reduce();
//                 }
//                 ops.push_back(c);
//                 ++i;
//             } else {
//                 ++i; // пропускаем пробелы и прочие разделители
//             }
//         }

//         while (!ops.empty()) reduce();
//         return vals.back();
//     }

//     void transform(int v) {
//         if (t[v].kind != Kind::Op) return;

//         transform(t[v].l);
//         transform(t[v].r);

//         // заменяем все поддеревья вида x * A на A * x
//         if (t[v].op == '*' && t[t[v].l].kind == Kind::Var) {
//             swap(t[v].l, t[v].r);
//         }
//     }

//     string label(int v) const {
//         if (t[v].kind == Kind::Num) return to_string(t[v].val);
//         if (t[v].kind == Kind::Var) return "x";
//         return string(1, t[v].op);
//     }

//     void printSideways(ostream& out, int v, int depth) const {
//         if (v < 0) return;
//         if (t[v].kind == Kind::Op) {
//             printSideways(out, t[v].r, depth + 1);
//         }
//         out << setw((depth + 1) * 4) << label(v) << '\n';
//         if (t[v].kind == Kind::Op) {
//             printSideways(out, t[v].l, depth + 1);
//         }
//     }
// };

// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);

//     ifstream in("FN1");
//     ofstream out("FN2");

//     if (!in || !out) return 0;

//     // Читаем все токены. Последний токен считаем значением x.
//     vector<string> tokens;
//     for (string s; in >> s; ) tokens.push_back(s);

//     if (tokens.size() < 2) return 0;

//     int xValue = stoi(tokens.back());
//     tokens.pop_back();

//     string expr;
//     for (const string& s : tokens) expr += s; // убираем все пробелы между токенами

//     ExpressionTree tr;
//     tr.xValue = xValue;

//     int root = tr.build(expr);
//     int answer = tr.t[root].val;

//     tr.transform(root);

//     out << answer << '\n';
//     tr.printSideways(out, root, 0);

//     return 0;
// }

enum class EKind { Num, Var, Op };

struct SNode {
    EKind Kind;
    char Op;
    int L;
    int R;
    int Val;
};

struct SExpressionTree {
    vector<SNode> T;
    int XValue = 0;

    int Precedence(char _C) const {
        if (_C == '+' || _C == '-') {
            return 1;
        }
        if (_C == '*' || _C == '/' || _C == '%') {
            return 2;
        }
        if (_C == '^') {
            return 3;
        }
        return 0;
    }

    bool IsOperator(char _C) const {
        return _C == '+' || _C == '-' || _C == '*' || _C == '/' || _C == '%' || _C == '^';
    }

    int FastPow(int _Base, int _Exp) const {
        long long Res = 1;
        long long B = _Base;
        while (_Exp > 0) {
            if (_Exp & 1) {
                Res *= B;
            }
            B *= B;
            _Exp >>= 1;
        }
        return (int)Res;
    }

    int Apply(char _Op, int _A, int _B) const {
        switch (_Op) {
            case '+': {
                return _A + _B;
            }
            case '-': {
                return _A - _B;
            }
            case '*': {
                return _A * _B;
            }
            case '/': {
                return _A / _B;
            }
            case '%': {
                return _A % _B;
            }
            case '^': {
                return FastPow(_A, _B);
            }
        }
        return 0;
    }

    int AddNum(int _V) {
        T.push_back({EKind::Num, 0, -1, -1, _V});
        return (int)T.size() - 1;
    }

    int AddVar() {
        T.push_back({EKind::Var, 0, -1, -1, XValue});
        return (int)T.size() - 1;
    }

    int AddOp(char _Op, int _L, int _R) {
        int V = Apply(_Op, T[_L].Val, T[_R].Val); // Computed operation result
        T.push_back({EKind::Op, _Op, _L, _R, V});
        return (int)T.size() - 1;
    }

    int Build(const string& _Expr) {
        vector<int> Vals;
        vector<char> Ops;

        auto Reduce = [&]() {
            char Op = Ops.back();
            Ops.pop_back();
            int R = Vals.back();
            Vals.pop_back();
            int L = Vals.back();
            Vals.pop_back();
            Vals.push_back(AddOp(Op, L, R));
        };

        size_t I = 0;
        while (I < _Expr.size()) {
            char C = _Expr[I];

            if (isdigit((unsigned char)C)) {
                int Num = 0; // Numeric accumulator
                while (I < _Expr.size() && isdigit((unsigned char)_Expr[I])) {
                    Num = Num * 10 + (_Expr[I] - '0');
                    ++I;
                }
                Vals.push_back(AddNum(Num));
            } else if (C == 'x') {
                Vals.push_back(AddVar());
                ++I;
            } else if (IsOperator(C)) {
                while (!Ops.empty() && Precedence(Ops.back()) >= Precedence(C)) {
                    Reduce();
                }
                Ops.push_back(C);
                ++I;
            } else {
                ++I; 
            }
        }

        while (!Ops.empty()) {
            Reduce();
        }
        return Vals.back();
    }

    void Transform(int _V) {
        if (T[_V].Kind != EKind::Op) {
            return;
        }

        Transform(T[_V].L);
        Transform(T[_V].R);

        if (T[_V].Op == '*' && T[T[_V].L].Kind == EKind::Var) {
            swap(T[_V].L, T[_V].R);
        }
    }

    string Label(int _V) const {
        if (T[_V].Kind == EKind::Num) {
            return to_string(T[_V].Val);
        }
        if (T[_V].Kind == EKind::Var) {
            return "x";
        }
        return string(1, T[_V].Op);
    }

    void PrintSideways(ostream& _Out, int _V, int _Depth) const {
        if (_V < 0) {
            return;
        }
        if (T[_V].Kind == EKind::Op) {
            PrintSideways(_Out, T[_V].R, _Depth + 1);
        }
        _Out << setw((_Depth + 1) * 4) << Label(_V) << '\n';
        if (T[_V].Kind == EKind::Op) {
            PrintSideways(_Out, T[_V].L, _Depth + 1);
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream In("FN1");
    ofstream Out("FN2");

    if (!In || !Out) {
        return 0;
    }

    vector<string> Tokens;
    string S;
    while (In >> S) {
        Tokens.push_back(S);
    }

    if (Tokens.size() < 2) {
        return 0;
    }

    int XValue = stoi(Tokens.back());
    Tokens.pop_back();

    string Expr;
    for (const string& Token : Tokens) {
        Expr += Token;
    }

    SExpressionTree Tr;
    Tr.XValue = XValue;

    int Root = Tr.Build(Expr);
    int Answer = Tr.T[Root].Val;

    Tr.Transform(Root);

    Out << Answer << '\n';
    Tr.PrintSideways(Out, Root, 0);

    return 0;
}