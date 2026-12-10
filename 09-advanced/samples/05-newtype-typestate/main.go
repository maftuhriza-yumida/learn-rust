package main

import (
    "fmt"
    "strings"
)

type TaskID uint64
type Title struct{ value string }
type New struct{}
type Valid struct{}

type TaskNew struct {
    id    TaskID
    title Title
}

type TaskValid struct {
    id    TaskID
    title Title
    done  bool
}

func (t TaskNew) validate() TaskValid { return TaskValid{id: t.id, title: t.title} }
func (t TaskValid) complete() TaskValid { t.done = true; return t }
func (t TaskValid) show() string {
    mark := " "
    if t.done { mark = "x" }
    return fmt.Sprintf("[%s] %d %s", mark, t.id, t.title.value)
}

func newTask(id uint64, raw string) (TaskNew, error) {
    trimmed := strings.TrimSpace(raw)
    if trimmed == "" {
        return TaskNew{}, fmt.Errorf("judul tidak boleh kosong")
    }
    if len(trimmed) > 100 {
        return TaskNew{}, fmt.Errorf("judul terlalu panjang")
    }
    return TaskNew{id: TaskID(id), title: Title{value: trimmed}}, nil
}

func main() {
    task, err := newTask(1, " belajar rust ")
    if err != nil {
        fmt.Println("error:", err)
        return
    }
    valid := task.validate()
    fmt.Println(valid.show())
    done := valid.complete()
    fmt.Println(done.show())

    if _, err := newTask(2, "   "); err != nil {
        fmt.Println("error:", err)
    }
}
