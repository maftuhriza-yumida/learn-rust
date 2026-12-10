package main

import "fmt"

type Vec2 struct {
    X, Y float64
}

func add(a, b Vec2) Vec2 { return Vec2{a.X + b.X, a.Y + b.Y} }
func neg(a Vec2) Vec2    { return Vec2{-a.X, -a.Y} }
func addAssign(a *Vec2, b Vec2) {
    a.X += b.X
    a.Y += b.Y
}

func show(label string, v Vec2) {
    fmt.Printf("%s Vec2 { x: %.1f, y: %.1f }\n", label, v.X, v.Y)
}

func main() {
    a := Vec2{1.0, 2.0}
    b := Vec2{3.0, -1.0}
    c := add(a, b)
    d := a
    addAssign(&d, b)
    show("a + b =", c)
    show("a + (-a) =", add(a, neg(a)))
    show("d after += =", d)
}
