fn main() {
    let nilai = vec![1, 2, 3, 4, 5];
    let total: i32 = nilai.iter().sum();
    println!("jumlah = {total}");
    for (i, v) in nilai.iter().enumerate() {
        println!("[{i}] = {v}");
    }
}
