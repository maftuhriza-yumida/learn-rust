package main

import (
    "fmt"
    "strconv"
    "strings"
)

type AppError struct {
    Kind   string
    Value  string
    Number int
}

type Result struct {
    Ok    bool
    Value int
    Err   AppError
}

func parse(s string) Result {
    v, err := strconv.Atoi(strings.TrimSpace(s))
    if err != nil {
        return Result{Err: AppError{Kind: "Parse", Value: s}}
    }
    return Result{Ok: true, Value: v}
}

func addPositive(left, right string) Result {
    a := parse(left)
    b := parse(right)
    if !a.Ok {
        return Result{Err: a.Err}
    }
    if !b.Ok {
        return Result{Err: b.Err}
    }
    if a.Value < 0 || b.Value < 0 {
        n := a.Value
        if b.Value < n {
            n = b.Value
        }
        return Result{Err: AppError{Kind: "Negative", Number: n}}
    }
    return Result{Ok: true, Value: a.Value + b.Value}
}

func debug(r Result) string {
    if r.Ok {
        return "Ok(" + strconv.Itoa(r.Value) + ")"
    }
    if r.Err.Kind == "Negative" {
        return "Err(Negative(" + strconv.Itoa(r.Err.Number) + "))"
    }
    return "Err(Parse { value: \"" + r.Err.Value + "\" })"
}

func main() {
    nums := []string{"1", "2", "3", "4", "5", "6"}
    sum, total, firstEven := 0, 0, 0
    found := false
    for _, s := range nums {
        n, _ := strconv.Atoi(s)
        if n != 3 {
            sum += n
        }
        total += n * 2
        if !found && n%2 == 0 {
            firstEven = n
            found = true
        }
    }
    fmt.Printf("sum = %d, total doubled = %d, first even = %d\n", sum, total, firstEven)

    fmt.Println("add_positive(2,3) =", debug(addPositive("2", "3")))
    fmt.Println("add_positive(-1,2) =", debug(addPositive("-1", "2")))
    fmt.Println("add_positive(1,x) =", debug(addPositive("1", "x")))
    ok := addPositive("1", "2")
    fmt.Println("matches! Ok(3):", ok.Ok && ok.Value == 3)
}
