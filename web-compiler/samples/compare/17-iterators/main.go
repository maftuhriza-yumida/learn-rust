package main

import (
    "fmt"
    "iter"
    "strings"
)

func rangeN() iter.Seq[int] {
    return func(yield func(int) bool) {
        for i := 1; i <= 10; i++ {
            if !yield(i) {
                return
            }
        }
    }
}

func filterEven(seq iter.Seq[int]) iter.Seq[int] {
    return func(yield func(int) bool) {
        for x := range seq {
            if x%2 == 0 {
                if !yield(x) {
                    return
                }
            }
        }
    }
}

func mapSquare(seq iter.Seq[int]) iter.Seq[int] {
    return func(yield func(int) bool) {
        for x := range seq {
            if !yield(x * x) {
                return
            }
        }
    }
}

func collect(seq iter.Seq[int]) []int {
    out := make([]int, 0)
    for v := range seq {
        out = append(out, v)
    }
    return out
}

func commaInts(v []int) string {
    parts := make([]string, len(v))
    for i, x := range v {
        parts[i] = fmt.Sprintf("%d", x)
    }
    return "[" + strings.Join(parts, ", ") + "]"
}

func main() {
    nums := rangeN()
    evensSq := collect(mapSquare(filterEven(nums)))

    sum := 0
    max := 0
    for x := range nums {
        sum += x
        if x > max {
            max = x
        }
    }

    words := []string{"rust", "is", "fun"}
    joined := strings.Join(words, " ")
    lengths := make([]int, len(words))
    for i, w := range words {
        lengths[i] = len(w)
    }

    flat := []int{1, 2, 3, 4, 5}

    fmt.Printf("evens_sq = %s\n", commaInts(evensSq))
    fmt.Printf("sum = %d, max = %d\n", sum, max)
    fmt.Printf("joined = %s, lengths = %s\n", joined, commaInts(lengths))
    fmt.Printf("flat = %s\n", commaInts(flat))
}