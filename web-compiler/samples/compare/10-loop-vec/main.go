package main

import "fmt"

func main() {
    nilai := []int{1, 2, 3, 4, 5}
    total := 0
    for _, v := range nilai {
        total += v
    }
    fmt.Println("jumlah =", total)
    for i, v := range nilai {
        fmt.Printf("[%d] = %d\n", i, v)
    }
}