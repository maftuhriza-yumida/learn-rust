package main

import "fmt"

func main() {
    p := make([]int, 3)
    p[0] = 1
    p[1] = 2
    p[2] = 3
    sum := 0
    for _, v := range p {
        sum += v
    }
    fmt.Println(sum)
}
