package main

import "fmt"

func main() {
    n := 7
    label := "ganjil"
    if n%2 == 0 {
        label = "genap"
    }
    fmt.Printf("%d adalah %s\n", n, label)
}
