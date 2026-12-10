package main

import (
    "fmt"
    "sync"
    "sync/atomic"
)

func main() {
    var hits int64
    atomic.AddInt64(&hits, 2)
    fmt.Println("cell =", hits)

    log := []string{"dimulai", "berjalan"}
        fmt.Printf("refcell = [\"%s\", \"%s\"]\n", log[0], log[1])

    shared := int64(0)
    shared += 5
    shared += 5
    fmt.Println("rc refcell =", shared)

    var counter int64
    var wg sync.WaitGroup
    for i := 0; i < 4; i++ {
        wg.Add(1)
        go func() {
            defer wg.Done()
            atomic.AddInt64(&counter, 1)
        }()
    }
    wg.Wait()
    fmt.Println("arc mutex =", counter)
}
