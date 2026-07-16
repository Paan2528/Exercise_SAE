use std::fs::File;
use std::fs::OpenOptions;
use std::fs::read_to_string;
use std::io;
use std::io::Write;

fn main() {
    let mut file_name = String::new();
    loop {
        println!("---------------------------------------------");
        println!("Bitte wählen Sie eine Zahl!");
        println!(" ");
        println!("1. Neue Datei erstellen und benenen");
        println!("2. Text in die Datei schreiben");
        println!("3. Inhalt der Datei auf der Konsole ausgeben");
        println!("4. Beenden");
        println!("---------------------------------------------");

        let mut w: i32 = 1;
        let mut input: String = String::new();

        std::io::stdin()
            .read_line(&mut input)
            .expect("Failed to read input");

        w = input.trim().parse().expect("Not a number");

        //creat File

        if w == 1 {
            println!("Bitte benenen Sie es ..");
            let mut input_name: String = String::new();
            std::io::stdin()
                .read_line(&mut input_name)
                .expect("Failed to read input");

            file_name = input_name.trim().to_string();
            match File::create(&file_name) {
                Ok(_) => println!("Done! und Ihr Dateiname lautet.. {}", file_name),
                Err(e) => println!("Something wrong!: {}", e),
            }
        } else if w == 2 {
            if file_name.is_empty() {
                println!("Bitte benennen Sie die Datei zuerst!");
                continue;
            }
            let mut file = OpenOptions::new()
                .write(true)
                .append(true)
                .open(&file_name)
                .expect("Can't open file!");

            println!("Bitte schreiben Sie ihre Datei auf ..");
            let mut text = String::new();
            io::stdin().read_line(&mut text).expect("Failed to read");
            //writing text
            file.write_all(text.as_bytes()).expect("Failed to write");
            println!("Successfully!");
        } else if w == 3 {
            match std::fs::read_to_string(&file_name) {
                Ok(content) => {
                    if content.is_empty() {
                        println!("File is empty")
                    } else {
                        println!("Die Informationen in der Datei lauten: ");
                        println!(" ");
                        println!("{}", content)
                    }
                }
                Err(e) => {
                    println!("Error!")
                }
            }
        } else if w == 4 {
            println!("Bis später!");
            break;
        }
    }
}
