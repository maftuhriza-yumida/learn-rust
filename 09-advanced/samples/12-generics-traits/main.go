package main

import "fmt"

type Point struct {
    X int
    Y int
}

func summarize(value interface{}) string {
    switch v := value.(type) {
    case int:
        return "<< " + fmt.Sprint(v) + " >>"
    case Point:
        return "<< (" + fmt.Sprint(v.X) + ", " + fmt.Sprint(v.Y) + ") >>"
    }
    return ""
}

func combine[T int | int64](left, right T) T {
    return left + right
}

func main() {
    values := []int{3, 9, 2, 7}
    max := values[0]
    for _, v := range values {
        if v > max {
            max = v
        }
    }
    fmt.Println("largest =", max)
    fmt.Println("summary =", summarize(42))
    fmt.Println("point =", summarize(Point{X: 1, Y: 2}))
    fmt.Println("combine =", combine(2, 3))
}
