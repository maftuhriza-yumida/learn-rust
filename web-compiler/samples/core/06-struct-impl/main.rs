#[derive(Debug)]
struct Rect {
    width: u32,
    height: u32,
}

impl Rect {
    fn new(width: u32, height: u32) -> Self {
        Self { width, height }
    }

    fn area(&self) -> u32 {
        self.width * self.height
    }
}

impl Rect {
    fn square(size: u32) -> Self {
        Self { width: size, height: size }
    }
}

fn main() {
    let r = Rect::new(10, 5);
    let s = Rect::square(3);
    println!("rect  = {:?}, area = {}", r, r.area());
    println!("square= {:?}, area = {}", s, s.area());
}
