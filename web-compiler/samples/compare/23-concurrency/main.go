package main

import (
    "fmt"
    "sort"
    "strconv"
    "strings"
    "sync"
    "sync/atomic"
)

func main() {
    results := make(chan int, 3)
    for i := 0; i < 3; i++ {
        go func(n int) { results <- n * n }(i)
    }
    vals := make([]int, 0, 3)
    for i := 0; i < 3; i++ {
        vals = append(vals, <-results)
    }
    sort.Ints(vals)
    parts := make([]string, len(vals))
    for i, v := range vals {
        parts[i] = strconv.Itoa(v)
    }
    fmt.Printf("results = [%s]\n", strings.Join(parts, ", "))

    var counter int64
    var wg sync.WaitGroup
    for i := 0; i < 5; i++ {
        wg.Add(1)
        go func() {
            defer wg.Done()
            atomic.AddInt64(&counter, 1)
        }()
    }
    wg.Wait()
    fmt.Printf("counter = %d\n", counter)
}
