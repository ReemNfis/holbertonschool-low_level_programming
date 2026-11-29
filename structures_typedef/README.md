# C - Structures, typedef

This project covers structures in C: grouping several values under one type, reaching them through a pointer, and giving the type a shorter name with `typedef`.

## Learning Objectives

- What structures are, and when, why and how to use them
- How to use `typedef`

## Requirements

- Editors: `vi`, `vim`, `emacs`
- Compiled on Ubuntu 20.04 LTS with `gcc -Wall -Werror -Wextra -pedantic -std=gnu89`
- Code follows the Betty style (`betty-style.pl`, `betty-doc.pl`)
- No global variables, no more than 5 functions per file
- Allowed: the standard library
- The structure and all prototypes in `dog.h`

## Files

| File | Description | How it works |
|---|---|---|
| [`dog.h`](./dog.h) | Header file | Include guard, `struct dog` with `name` (`char *`), `age` (`float`) and `owner` (`char *`), the alias `dog_t`, and the prototypes |
| [`1-init_dog.c`](./1-init_dog.c) | `init_dog`: initializes a variable of type `struct dog` | Does nothing if `d` is `NULL`; otherwise sets the three members through the pointer with `->` |
| [`2-print_dog.c`](./2-print_dog.c) | `print_dog`: prints a `struct dog` | Does nothing if `d` is `NULL`; prints `(nil)` for a `NULL` `name` or `owner`, and the age with `%f` |
| [`4-new_dog.c`](./4-new_dog.c) | `new_dog`: creates a new dog | Returns `NULL` if `name` or `owner` is `NULL`; allocates the struct, then a copy of `name` and a copy of `owner`; if one allocation fails, frees what was already allocated and returns `NULL` |
| [`5-free_dog.c`](./5-free_dog.c) | `free_dog`: frees a dog created by `new_dog` | Does nothing if `d` is `NULL`; frees `name` and `owner` first, then the struct |

## Concepts

### Structures

```c
struct dog
{
	char *name;
	float age;
	char *owner;
};
```

A structure groups values of different types under one name. Each value is a member. A variable of this type holds all three members together, in this order in memory, and the compiler may add padding between them so each member is aligned.

### Accessing members

```c
struct dog my_dog;
struct dog *d;

my_dog.age = 3.5;      /* the variable itself: dot */
d = &my_dog;
d->age = 3.5;          /* through a pointer: arrow */
```

`.` is used on a structure variable, and `->` on a pointer to a structure. `d->age` is a shorter way to write `(*d).age`. A function receives a pointer when it must change the caller's structure, as `init_dog` does.

### typedef

```c
typedef struct dog
{
	...
} dog_t;
```

`typedef` gives an existing type a new name. After it, `dog_t` and `struct dog` are the same type, so `dog_t *d;` can be written instead of `struct dog *d;`.

### Owning copies of strings

`new_dog` does not store the `name` and `owner` pointers it receives. It allocates new memory and copies the strings into it, so the dog stays valid even if the caller's strings change or disappear. The dog then owns three heap blocks: the struct, the name and the owner. `free_dog` frees them in the opposite order: the two strings first, then the struct, because the addresses of the strings are stored inside the struct.

## Usage

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 5-main.c 4-new_dog.c 5-free_dog.c -o e
valgrind --leak-check=full ./e
```

## Author

Reem Alnufaisi - [GitHub](https://github.com/ReemNfis)
