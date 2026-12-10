package main

import "fmt"

func part(text string) string {
    if text == "" {
        return ""
    }
    return text[:1]
}

func longest(x, y string) string {
    if len(x) >= len(y) {
        return x
    }
    return y
}

func main() {
    text := "hello rust"
    fmt.Println("part =", part(text))
    fmt.Println("longest =", longest(text, "hi"))
}
