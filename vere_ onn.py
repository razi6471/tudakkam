import random

secret = "".join(random.sample("0123456789", 4))
print("Guess the 4-digit code (no repeated digits).")

tries = 8
while tries > 0:
    guess = input(f"{tries} tries left: ")
    if len(guess) != 4 or any(c not in "0123456789" for c in guess) or len(set(guess)) != 4:
        print("Enter 4 different digits.")
        continue
    if guess == secret:
        print("You cracked it!")
        break
    exact = sum(g == s for g, s in zip(guess, secret))
    misplaced = len(set(guess) & set(secret)) - exact
    print(f"Right place: {exact}, wrong place: {misplaced}")
    tries -= 1
else:
    print("Out of tries. The code was", secret)