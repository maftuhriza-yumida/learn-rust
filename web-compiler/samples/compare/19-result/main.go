package main

import "fmt"

type Result struct {
    Ok    bool
    Value float64
    Err   string
}

func bagi(a, b float64) Result {
    if b == 0 {
        return Result{Err: "bagi dengan nol"}
    }
    return Result{Ok: true, Value: a / b}
}

func main() {
    r1 := bagi(10.0, 4.0)
    if r1.Ok {
        fmt.Printf("Ok(%g)\n", r1.Value)
    } else {
        fmt.Printf("Err(%q)\n", r1.Err)
    }
    r2 := bagi(1.0, 0.0)
    if r2.Ok {
        fmt.Printf("Ok(%g)\n", r2.Value)
    } else {
        fmt.Printf("Err(%q)\n", r2.Err)
    }
}
