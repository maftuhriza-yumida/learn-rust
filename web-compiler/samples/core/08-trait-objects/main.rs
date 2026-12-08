trait Animal {
    fn name(&self) -> &str;
    fn speak(&self) -> String;
}

struct Dog;
struct Cat;

impl Animal for Dog {
    fn name(&self) -> &str {
        "dog"
    }

    fn speak(&self) -> String {
        "woof".to_string()
    }
}

impl Animal for Cat {
    fn name(&self) -> &str {
        "cat"
    }

    fn speak(&self) -> String {
        "meow".to_string()
    }
}

fn main() {
    let animals: Vec<Box<dyn Animal>> = vec![Box::new(Dog), Box::new(Cat)];
    for a in &animals {
        println!("{}: {}", a.name(), a.speak());
    }
}
