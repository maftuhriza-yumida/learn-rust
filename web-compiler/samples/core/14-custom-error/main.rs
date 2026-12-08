use std::fmt;

#[derive(Debug)]
enum AppError {
    Parse { value: String },
    ZeroDivisor,
}

impl fmt::Display for AppError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            AppError::Parse { value } => write!(f, "tidak bisa parse '{value}'"),
            AppError::ZeroDivisor => write!(f, "bagi dengan nol"),
        }
    }
}

impl std::error::Error for AppError {}

fn parse_number(s: &str) -> Result<i32, AppError> {
    s.trim()
        .parse::<i32>()
        .map_err(|_| AppError::Parse { value: s.to_string() })
}

fn divide(a: i32, b: i32) -> Result<i32, AppError> {
    if b == 0 {
        return Err(AppError::ZeroDivisor);
    }
    Ok(a / b)
}

fn run() -> Result<String, AppError> {
    let x = parse_number("10")?;
    let y = parse_number("0")?;
    let z = divide(x, y)?;
    Ok(format!("{x} / {y} = {z}"))
}

fn main() {
    match run() {
        Ok(msg) => println!("{msg}"),
        Err(e) => println!("error: {e}"),
    }
    println!("parse '42' = {:?}", parse_number("42"));
    println!("parse 'abc' = {:?}", parse_number("abc"));
}
