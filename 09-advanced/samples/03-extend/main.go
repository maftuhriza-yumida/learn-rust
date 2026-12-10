package main

import (
    "fmt"
    "strings"
)

func shout(s string) string { return strings.ToUpper(s) + "!" }
func wordCount(s string) int { return len(strings.Fields(s)) }
func isEven(n int) bool { return n%2 == 0 }
func squared(n int) int64 { v := int64(n); return v * v }

type Wrapper struct{ v int }

func (w Wrapper) Label() string { return fmt.Sprintf("W(%d)", w.v) }
func (w Wrapper) Doubled() int { return w.v * 2 }

type Minutes struct{ value uint64 }

func FromU32(value uint32) Minutes { return Minutes{value: uint64(value)} }
func (m Minutes) String() string { return fmt.Sprintf("%d menit", m.value) }

func main() {
    text := "halo rust"
    fmt.Printf("%s (kata = %d)\n", shout(text), wordCount(text))

    n := 7
    fmt.Printf("%d even=%t, squared=%d\n", n, isEven(n), squared(n))

    wrapper := Wrapper{v: 21}
    fmt.Printf("%s doubled=%d\n", wrapper.Label(), wrapper.Doubled())

    minutes := FromU32(90)
    fmt.Println("from:", minutes)
    direct := FromU32(30)
    fmt.Println("direct:", direct)
}
