struct Stack<T> {
    items: Vec<T>,
}

impl<T> Stack<T> {
    fn new() -> Self {
        Self { items: Vec::new() }
    }

    fn push(&mut self, value: T) {
        self.items.push(value);
    }

    fn pop(&mut self) -> Option<T> {
        self.items.pop()
    }

    fn peek(&self) -> Option<&T> {
        self.items.last()
    }

    fn is_empty(&self) -> bool {
        self.items.is_empty()
    }
}

fn largest<T: PartialOrd + Copy>(list: &[T]) -> T {
    let mut max = list[0];
    for v in list {
        if *v > max {
            max = *v;
        }
    }
    max
}

fn main() {
    let mut stack = Stack::new();
    stack.push(10);
    stack.push(20);
    stack.push(30);
    println!("peek = {:?}", stack.peek());
    let popped = stack.pop();
    println!("pop = {:?}, empty = {}", popped, stack.is_empty());

    let numbers = [3, 1, 4, 1, 5];
    println!("largest number = {}", largest(&numbers));

    let words = ["banana", "kiwi", "apple"];
    println!("largest word = {}", largest(&words));
}
