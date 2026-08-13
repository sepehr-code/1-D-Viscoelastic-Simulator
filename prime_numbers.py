def is_prime(n):
    """Check if a number is prime."""
    if n < 2:
        return False
    if n == 2:
        return True
    if n % 2 == 0:
        return False
    for i in range(3, int(n ** 0.5) + 1, 2):
        if n % i == 0:
            return False
    return True


def get_first_n_primes(n):
    """Return a list of the first n prime numbers."""
    primes = []
    candidate = 2
    while len(primes) < n:
        if is_prime(candidate):
            primes.append(candidate)
        candidate += 1
    return primes


def main():
    while True:
        try:
            user_input = input("Enter the number of prime numbers to display (or 'q' to quit): ")
            if user_input.lower() == 'q':
                print("Goodbye!")
                break
            
            x = int(user_input)
            if x <= 0:
                print("Please enter a positive integer.")
                continue
            
            primes = get_first_n_primes(x)
            print(f"The first {x} prime number(s): {', '.join(map(str, primes))}")
            print()
        except ValueError:
            print("Invalid input. Please enter a valid integer.")


if __name__ == "__main__":
    main()
