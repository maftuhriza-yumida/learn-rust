package main

import (
    "fmt"
    "math"
)

type Shape interface {
    Area() float64
    Name() string
}

type Circle struct{ R float64 }

func (c Circle) Area() float64 { return math.Pi * c.R * c.R }
func (c Circle) Name() string { return "circle" }

type Square struct{ Side float64 }

func (s Square) Area() float64 { return s.Side * s.Side }
func (s Square) Name() string { return "square" }

func totalGeneric[T Shape](items []T) float64 {
    sum := 0.0
    for _, s := range items {
        sum += s.Area()
    }
    return sum
}

func totalDynamic(items []Shape) float64 {
    sum := 0.0
    for _, s := range items {
        sum += s.Area()
    }
    return sum
}

type Shape2 struct {
    Kind string
    Value float64
}

func (s Shape2) Area() float64 {
    if s.Kind == "circle" {
        return math.Pi * s.Value * s.Value
    }
    return s.Value * s.Value
}

func main() {
    circles := []Circle{{1}, {2}}
    fmt.Printf("generic   = %.2f\n", totalGeneric(circles))

    shapes := []Shape{Circle{2}, Square{3}}
    for _, s := range shapes {
        fmt.Printf("dyn       = %s %.2f\n", s.Name(), s.Area())
    }
    fmt.Printf("dyn total = %.2f\n", totalDynamic(shapes))

    all := []Shape2{{"circle", 1}, {"square", 2}}
    sum := 0.0
    for _, s := range all {
        sum += s.Area()
    }
    fmt.Printf("enum      = %.2f\n", sum)
}