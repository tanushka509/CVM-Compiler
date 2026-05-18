#pragma once

#include <memory>
#include <string>

class Expr{
    public:
        virtual ~Expr()=default;//use the deafualt complier destructor

};
class NumberExpr : public Expr{
    public:
        int value ;
        NumberExpr(int v){
            value=v;
        }

};
class Variable : public Expr{
    public:
        std::string name;
        Variable(const std:: string &n){
            name=n;
        }

};
class BinaryExpr :public Expr{
    public:
        std::string op;
        std::shared_ptr<Expr> left;
        std::shared_ptr<Expr> right;
        BinaryExpr(
        const std::string& oper,
        std::shared_ptr<Expr> l,
        std::shared_ptr<Expr> r
    )
        : op(oper), left(l), right(r) {}
};
class Stmt {
public:
    virtual ~Stmt() = default;
};
class PrintStmt : public Stmt {
public:
    std::shared_ptr<Expr> expression;

    PrintStmt(std::shared_ptr<Expr> expr)
        : expression(expr) {}
};
class LetStmt : public Stmt {
public:
    std::string name;

    std::shared_ptr<Expr> value;

    LetStmt(
        const std::string& n,
        std::shared_ptr<Expr> val
    )
        : name(n), value(val) {}
};