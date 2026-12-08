use std::cell::RefCell;
use std::rc::Rc;

fn main() {
    let b = Box::new(5);
    println!("box = {b}");

    let shared = Rc::new(vec![1, 2, 3]);
    let a = Rc::clone(&shared);
    let c = Rc::clone(&shared);
    println!("strong_count = {}", Rc::strong_count(&shared));
    println!("a = {:?}, c[0] = {}", a, c[0]);

    let cell = Rc::new(RefCell::new(0));
    {
        let mut tmp = cell.borrow_mut();
        *tmp += 10;
    }
    println!("cell = {}", *cell.borrow());
}
