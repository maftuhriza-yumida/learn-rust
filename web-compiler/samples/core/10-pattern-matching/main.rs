struct Point {
    x: i32,
    y: i32,
}

fn classify(n: i32) -> &'static str {
    match n {
        i if i < 0 => "negatif",
        0 => "nol",
        1..=9 => "satu digit",
        10..=99 => "dua digit",
        _ => "lebih besar",
    }
}

fn main() {
    let pairs = [(1, "satuan"), (2, "dua")];
    for (a, b) in pairs {
        println!("{a} -> {b}");
    }

    let Point { x, y } = Point { x: 3, y: 4 };
    println!("destructure = ({x}, {y})");

    let value: Option<i32> = Some(7);
    match value {
        Some(v) if v > 5 => println!("big: {v}"),
        Some(v) => println!("small: {v}"),
        None => println!("none"),
    }

    match (0, 5) {
        (0, _) => println!("first zero"),
        (_, 0) => println!("second zero"),
        (a, b) if a == b => println!("equal"),
        _ => println!("other"),
    }

    let found = Some(Point { x: 5, y: 5 });
    match found {
        Some(Point { x, y }) if x == y => println!("diagonal ({x}, {y})"),
        Some(Point { x, y }) => println!("point ({x}, {y})"),
        None => println!("none"),
    }

    for n in [-5, 0, 7, 42] {
        println!("{n} -> {}", classify(n));
    }
}
