package main

import "fmt"

type Rect struct {
    width, height int
}

func (r Rect) area() int {
    return r.width * r.height
}

func main() {
    r := Rect{width: 10, height: 5}
    fmt.Println("area =", r.area())
}
