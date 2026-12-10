fn main() {
    let base = 10;
    let add_base = |x: i32| x + base;
    let double = |x: i32| x * 2;

    let mut values = vec![1, 2, 3];
    values = values.iter().map(|&v| double(v)).collect();
    let total: i32 = values.iter().map(|&v| add_base(v)).sum();

    println!("values = {values:?}, total = {total}");

    let name = String::from("Rust");
    let greet = move || println!("salamat dari {name}");
    greet();
}
