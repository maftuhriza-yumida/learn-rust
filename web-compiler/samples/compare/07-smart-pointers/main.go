package main

import "fmt"

func main() {
    a := new(int)
    *a = 10
    b := a
    *b += 5
    fmt.Println(*a, *b)
}
