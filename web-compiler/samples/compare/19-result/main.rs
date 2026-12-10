fn bagi(a: f64, b: f64) -> Result<f64, String> {
    if b == 0.0 { Err("bagi dengan nol".to_string()) } else { Ok(a / b) }
}

fn main() {
    println!("{:?}", bagi(10.0, 4.0));
    println!("{:?}", bagi(1.0, 0.0));
}
