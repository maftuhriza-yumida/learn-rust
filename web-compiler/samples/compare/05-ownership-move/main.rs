fn main() {
    let a = String::from("rust");
    let b = a.clone();
    println!("{} {}", a, b);
    let c = a;
    println!("{}", c);
}
