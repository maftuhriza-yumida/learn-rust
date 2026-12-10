package main

import "fmt"

type Message struct {
    kind string
    x, y int
    text string
    r, g, b uint8
}

func (m Message) describe() string {
    switch m.kind {
    case "quit":
        return "quit"
    case "move":
        return fmt.Sprintf("move to (%d, %d)", m.x, m.y)
    case "write":
        return "write: " + m.text
    case "color":
        return fmt.Sprintf("color (%d, %d, %d)", m.r, m.g, m.b)
    }
    return ""
}

func main() {
    messages := []Message{
        {kind: "quit"},
        {kind: "move", x: 10, y: 20},
        {kind: "write", text: "hello"},
        {kind: "color", r: 255, g: 0, b: 128},
    }
    for _, m := range messages {
        fmt.Println(m.describe())
    }
}