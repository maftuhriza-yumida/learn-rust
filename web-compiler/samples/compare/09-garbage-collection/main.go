package main

import "fmt"

func main() {
    total := 0
    for i := 0; i < 1000; i++ {
        data := make([]int, 100)
        data[0] = i
        total += data[0]
    }
    fmt.Println("total =", total)
}
