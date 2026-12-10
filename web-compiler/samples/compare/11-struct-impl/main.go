package main

import "fmt"

type Rect struct {
    width  uint32
    height uint32
}

func newRect(w, h uint32) Rect { return Rect{width: w, height: h} }
func squareRect(s uint32) Rect { return newRect(s, s) }

func (r Rect) area() uint32 { return r.width * r.height }

func (r Rect) debug() string {
    return fmt.Sprintf("Rect { width: %d, height: %d }", r.width, r.height)
}

func main() {
    r := newRect(10, 5)
    s := squareRect(3)
    fmt.Printf("rect  = %s, area = %d\n", r.debug(), r.area())
    fmt.Printf("square= %s, area = %d\n", s.debug(), s.area())
}