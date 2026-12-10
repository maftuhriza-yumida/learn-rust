use std::cell::RefCell;
use std::rc::Rc;

fn main() {
    let a = Rc::new(RefCell::new(10));
    let b = Rc::clone(&a);
    *b.borrow_mut() += 5;
    println!("{} {}", *a.borrow(), *b.borrow());
}
