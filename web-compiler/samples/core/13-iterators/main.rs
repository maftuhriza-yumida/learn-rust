fn main() {
    let nums: Vec<i32> = (1..=10).collect();
    let evens_sq: Vec<i32> = nums.iter().filter(|&&x| x % 2 == 0).map(|&x| x * x).collect();
    let sum: i32 = nums.iter().sum();
    let max = nums.iter().copied().max().unwrap();

    let words = vec!["rust", "is", "fun"];
    let joined = words.join(" ");
    let lengths: Vec<usize> = words.iter().map(|w| w.len()).collect();

    let flat: Vec<i32> = vec![1, 2, 3].into_iter().chain(vec![4, 5]).collect();

    println!("evens_sq = {evens_sq:?}");
    println!("sum = {sum}, max = {max}");
    println!("joined = {joined}, lengths = {lengths:?}");
    println!("flat = {flat:?}");
}
