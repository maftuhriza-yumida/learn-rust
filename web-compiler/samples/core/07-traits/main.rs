trait Shape {
    fn area(&self) -> f64;
    fn name(&self) -> String {
        "shape".to_string()
    }
}

struct Circle {
    r: f64,
}

struct Square {
    side: f64,
}

impl Shape for Circle {
    fn area(&self) -> f64 {
        std::f64::consts::PI * self.r * self.r
    }
}

impl Shape for Square {
    fn area(&self) -> f64 {
        self.side * self.side
    }

    fn name(&self) -> String {
        "square".to_string()
    }
}

fn total_area<T: Shape>(items: &[T]) -> f64 {
    items.iter().map(|s| s.area()).sum()
}

fn main() {
    let circles = vec![Circle { r: 1.0 }, Circle { r: 2.0 }];
    let squares = vec![Square { side: 2.0 }, Square { side: 3.0 }];
    println!("circle area = {:.2}", circles[0].area());
    println!("square name = {}", squares[1].name());
    println!("total circles = {:.2}", total_area(&circles));
    println!("total squares = {:.2}", total_area(&squares));
}
