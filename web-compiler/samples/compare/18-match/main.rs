fn main() {
    let n = 7;
    let label = match n % 2 {
        0 => "genap",
        _ => "ganjil",
    };
    println!("{n} adalah {label}");
}
