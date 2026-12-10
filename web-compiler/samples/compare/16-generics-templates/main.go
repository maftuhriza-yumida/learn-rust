package main

import (
    "cmp"
    "fmt"
)

type Stack[T any] struct {
    items []T
}

func newStack[T any]() *Stack[T] { return &Stack[T]{} }

func (s *Stack[T]) push(value T) { s.items = append(s.items, value) }

func (s *Stack[T]) pop() (T, bool) {
    if len(s.items) == 0 {
        var zero T
        return zero, false
    }
    v := s.items[len(s.items)-1]
    s.items = s.items[:len(s.items)-1]
    return v, true
}

func (s *Stack[T]) peek() (T, bool) {
    if len(s.items) == 0 {
        var zero T
        return zero, false
    }
    return s.items[len(s.items)-1], true
}

func (s *Stack[T]) isEmpty() bool { return len(s.items) == 0 }

func largest[T cmp.Ordered](list []T) T {
    max := list[0]
    for _, v := range list {
        if v > max {
            max = v
        }
    }
    return max
}

func main() {
    stack := newStack[int]()
    stack.push(10)
    stack.push(20)
    stack.push(30)
    if peek, ok := stack.peek(); ok {
        fmt.Printf("peek = Some(%d)\n", peek)
    } else {
        fmt.Println("peek = None")
    }

    if popped, ok := stack.pop(); ok {
        fmt.Printf("pop = Some(%d), empty = %v\n", popped, stack.isEmpty())
    } else {
        fmt.Printf("pop = None, empty = %v\n", stack.isEmpty())
    }

    numbers := []int{3, 1, 4, 1, 5}
    fmt.Println("largest number =", largest(numbers))

    words := []string{"banana", "kiwi", "apple"}
    fmt.Println("largest word =", largest(words))
}