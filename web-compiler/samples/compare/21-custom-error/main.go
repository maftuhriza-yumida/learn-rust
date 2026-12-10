package main

import (
    "fmt"
    "strconv"
    "strings"
)

type AppError struct {
    Kind  string
    Value string
}

func (e AppError) Error() string {
    if e.Kind == "ZeroDivisor" {
        return "bagi dengan nol"
    }
    return "tidak bisa parse '" + e.Value + "'"
}

type Result struct {
    Ok    bool
    Value int
    Err   AppError
}

func parse_number(s string) Result {
    v, err := strconv.Atoi(strings.TrimSpace(s))
    if err != nil {
        return Result{Err: AppError{Kind: "Parse", Value: s}}
    }
    return Result{Ok: true, Value: v}
}

func divide(a, b int) Result {
    if b == 0 {
        return Result{Err: AppError{Kind: "ZeroDivisor"}}
    }
    return Result{Ok: true, Value: a / b}
}

func debug(r Result) string {
    if r.Ok {
        return "Ok(" + strconv.Itoa(r.Value) + ")"
    }
    if r.Err.Kind == "ZeroDivisor" {
        return "Err(ZeroDivisor)"
    }
    return "Err(Parse { value: \"" + r.Err.Value + "\" })"
}

func main() {
    x := parse_number("10")
    y := parse_number("0")
    z := divide(x.Value, y.Value)
    if z.Ok {
        fmt.Println(z.Value)
    } else {
        fmt.Println("error:", z.Err)
    }
    fmt.Println("parse '42' =", debug(parse_number("42")))
    fmt.Println("parse 'abc' =", debug(parse_number("abc")))
}
