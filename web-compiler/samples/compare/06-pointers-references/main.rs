fn main() {
    let mut x = 10;
    let r = &x;
    println!("{}", r);
    let m = &mut x;
    *m = 20;
    println!("{}", x);
}
