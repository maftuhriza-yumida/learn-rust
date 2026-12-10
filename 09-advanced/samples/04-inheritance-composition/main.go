package main

import (
    "fmt"
    "math"
)

type Base struct {
    ID        uint64
    CreatedAt uint64
}

type Entity interface {
    ID() uint64
}

type Auditable interface {
    Entity
    CreatedAt() uint64
}

type User struct {
    base Base
    name string
}

func NewUser(id uint64, name string) User {
    return User{base: Base{ID: id, CreatedAt: 1700000000}, name: name}
}

func (u User) ID() uint64           { return u.base.ID }
func (u User) CreatedAt() uint64    { return u.base.CreatedAt }
func (u User) Display() string      { return fmt.Sprintf("#%d %s (dibuat %d)", u.ID(), u.name, u.CreatedAt()) }

type Shape2 struct {
    Kind  string
    Value float64
}

func (s Shape2) Area() float64 {
    if s.Kind == "circle" {
        return math.Pi * s.Value * s.Value
    }
    return s.Value * s.Value
}

func main() {
    user := NewUser(1, "Sinta")
    fmt.Println(user.Display())

    shapes := []Shape2{{"circle", 1}, {"square", 2}}
    for _, shape := range shapes {
        fmt.Printf("area = %.2f\n", shape.Area())
    }
}
