fn main() {
    let a = String::from("rust");
    let b = a.clone();
    println!("{a} vs {b} (clone)");
    let c = a;
    println!("{c} (move)");
}
