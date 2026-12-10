struct Excerpt<'a> {
    text: &'a str,
}

impl<'a> Excerpt<'a> {
    fn part(&self) -> &'a str {
        &self.text[..1.min(self.text.len())]
    }
}

fn longest<'a>(x: &'a str, y: &'a str) -> &'a str {
    if x.len() >= y.len() {
        x
    } else {
        y
    }
}

fn main() {
    let text = String::from("hello rust");
    let ex = Excerpt { text: &text };
    println!("part = {}", ex.part());
    println!("longest = {}", longest(&text, "hi"));
}
