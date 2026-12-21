use std::fs::File;
use std::io::{BufRead, BufReader, BufWriter, Error, ErrorKind, Result, Write};

pub struct TextWriter {
    file: BufWriter<File>,
}

impl TextWriter {
    pub fn new(path: &str, kind: &str, size: usize) -> Result<Self> {
        let mut file = BufWriter::new(File::create(path)?);
        writeln!(file, "LR3:{kind}")?;
        writeln!(file, "{size}")?;
        Ok(Self { file })
    }

    pub fn write(&mut self, value: &str) -> Result<()> {
        for symbol in value.chars() {
            match symbol {
                '\\' => self.file.write_all(b"\\\\")?,
                '\n' => self.file.write_all(b"\\n")?,
                '\r' => self.file.write_all(b"\\r")?,
                _ => write!(self.file, "{symbol}")?,
            }
        }
        writeln!(self.file)
    }

    pub fn finish(mut self) -> Result<()> {
        self.file.flush()
    }
}

pub struct TextReader {
    file: BufReader<File>,
    count: usize,
}

impl TextReader {
    pub fn new(path: &str, kind: &str) -> Result<Self> {
        let file = BufReader::new(File::open(path)?);
        let mut reader = Self { file, count: 0 };
        if reader.line()? != format!("LR3:{kind}") {
            return Err(invalid("Некорректный тип структуры"));
        }
        reader.count = reader
            .line()?
            .parse()
            .map_err(|_| invalid("Некорректное число элементов"))?;
        Ok(reader)
    }

    pub fn size(&self) -> usize {
        self.count
    }

    fn line(&mut self) -> Result<String> {
        let mut line = String::new();
        if self.file.read_line(&mut line)? == 0 || !line.ends_with('\n') {
            return Err(invalid("Файл оборван"));
        }
        line.pop();
        if line.ends_with('\r') {
            line.pop();
        }
        Ok(line)
    }

    pub fn read(&mut self) -> Result<String> {
        let line = self.line()?;
        let mut chars = line.chars();
        let mut value = String::new();
        while let Some(symbol) = chars.next() {
            if symbol == '\\' {
                match chars.next() {
                    Some('\\') => value.push('\\'),
                    Some('n') => value.push('\n'),
                    Some('r') => value.push('\r'),
                    _ => return Err(invalid("Неизвестная управляющая последовательность")),
                }
            } else {
                value.push(symbol);
            }
        }
        Ok(value)
    }

    pub fn finish(&mut self) -> Result<()> {
        if !self.file.fill_buf()?.is_empty() {
            return Err(invalid("Лишние данные в файле"));
        }
        Ok(())
    }
}

fn invalid(message: &str) -> Error {
    Error::new(ErrorKind::InvalidData, message)
}
