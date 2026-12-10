package main

import (
    "fmt"
    "math"
)

type Shape interface {
    Area() float64
    Name() string
}

type Circle struct{ r float64 }

func (c Circle) Area() float64 { return math.Pi * c.r * c.r }
func (c Circle) Name() string { return "circle" }

type Square struct{ side float64 }

func (s Square) Area() float64 { return s.side * s.side }
func (s Square) Name() string { return "square" }

func totalArea(items []Shape) float64 {
    sum := 0.0
    for _, x := range items {
        sum += x.Area()
    }
    return sum
}

func main() {
    circles := []Shape{Circle{1.0}, Circle{2.0}}
    squares := []Shape{Square{2.0}, Square{3.0}}
    fmt.Printf("circle area = %.2f\n", circles[0].Area())
    fmt.Printf("square name = %s\n", squares[1].Name())
    fmt.Printf("total circles = %.2f\n", totalArea(circles))
    fmt.Printf("total squares = %.2f\n", totalArea(squares))
}