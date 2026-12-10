package main

import (
    "fmt"
    "strings"
)

type Wrapper struct{ v int }

func (w *Wrapper) Deref() int { return w.v }

type sharedSlice struct {
    data []string
    refs int
}

func main() {
    boxed := 5
    fmt.Println("box =", boxed+1)

    base := []string{"rust", "wasm"}
    sh := &sharedSlice{data: base, refs: 1}
    sh.refs++
    first := sh.data
    sh.refs++
    second := sh.data
    fmt.Println("arc strong =", sh.refs)
    fmt.Printf("[\"%s\", \"%s\"] / [\"%s\", \"%s\"]\n", sh.data[0], sh.data[1], first[0], first[1])

    owned := "kata panjang"
    fmt.Println("cow =", strings.ToUpper(owned))

    wrapped := &Wrapper{v: 42}
    fmt.Println("deref =", wrapped.Deref()+8)
    fmt.Println("deref method =", wrapped.Deref()+1)
    _ = second
}
