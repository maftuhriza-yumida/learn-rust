package main

import "fmt"

type Animal interface {
    Name() string
    Speak() string
}

type Dog struct{}

func (Dog) Name() string  { return "dog" }
func (Dog) Speak() string { return "woof" }

type Cat struct{}

func (Cat) Name() string  { return "cat" }
func (Cat) Speak() string { return "meow" }

func main() {
    animals := []Animal{Dog{}, Cat{}}
    for _, a := range animals {
        fmt.Println(a.Name()+": "+a.Speak())
    }
}