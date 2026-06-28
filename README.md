# passgen

A lightweight CLI password generator written in C++. Generates secure passwords with entropy analysis so you know exactly how strong your password is.

## Build

```bash
g++ passgen.cpp -o passgen
```

## Usage

```bash
./passgen -l <length>
```

### Examples

```bash
./passgen -l 16    # 16-character password
./passgen -l 32    # 32-character password
```

### Sample output

```
k9Rp2mXvN4wQjL8a
Entropy: 95.3 bits
Your password is strong
```

## Features

- Secure random generation via `/dev/urandom`
- Entropy calculation in bits
- Password strength rating (weak / medium / strong)
- Input validation

## Strength thresholds

| Rating | Entropy     |
|--------|-------------|
| Weak   | < 28 bits   |
| Medium | 28–36 bits  |
| Strong | > 36 bits   |
