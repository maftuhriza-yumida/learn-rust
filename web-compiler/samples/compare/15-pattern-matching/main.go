package main

import "fmt"

type Point struct {
    x int
    y int
}

func classify(n int) string {
    switch {
    case n < 0:
        return "negatif"
    case n == 0:
        return "nol"
    case n >= 1 && n <= 9:
        return "satu digit"
    case n >= 10 && n <= 99:
        return "dua digit"
    default:
        return "lebih besar"
    }
}

type pair struct {
    a int
    b string
}

func main() {
    pairs := []pair{{1, "satuan"}, {2, "dua"}}
    for _, p := range pairs {
        fmt.Printf("%d -> %s\n", p.a, p.b)
    }

    p := Point{3, 4}
    fmt.Printf("destructure = (%d, %d)\n", p.x, p.y)

    value := 7
    if value > 5 {
        fmt.Printf("big: %d\n", value)
    } else {
        fmt.Printf("small: %d\n", value)
    }

    a, b := 0, 5
    switch {
    case a == 0:
        fmt.Println("first zero")
    case b == 0:
        fmt.Println("second zero")
    case a == b:
        fmt.Println("equal")
    default:
        fmt.Println("other")
    }

    found := Point{5, 5}
    if found.x == found.y {
        fmt.Printf("diagonal (%d, %d)\n", found.x, found.y)
    } else {
        fmt.Printf("point (%d, %d)\n", found.x, found.y)
    }

    for _, n := range []int{-5, 0, 7, 42} {
        fmt.Printf("%d -> %s\n", n, classify(n))
    }
}