package main

import (
    "fmt"
    "strconv"
    "strings"
)

func main() {
    base := 10
    add_base := func(x int) int { return x + base }
    double := func(x int) int { return x * 2 }

    values := []int{1, 2, 3}
    for i := range values {
        values[i] = double(values[i])
    }
    total := 0
    for _, v := range values {
        total += add_base(v)
    }

    parts := make([]string, len(values))
    for i, v := range values {
        parts[i] = strconv.Itoa(v)
    }
    fmt.Printf("values = [%s], total = %d\n", strings.Join(parts, ", "), total)

    name := "Rust"
    greet := func() { fmt.Println("salamat dari", name) }
    greet()
}
