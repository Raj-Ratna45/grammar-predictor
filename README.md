# Grammar Predictor
A C11 command-line assistant for short English sentences. Type a subject pronoun to predict three possible next words, or enter a sentence to see suggested edits.

```sh
cc -std=c11 -Wall -Wextra predictor.c -o predictor
printf 'She play cricket.\nThey\n' | ./predictor
sh test.sh
```

```text
She plays cricket.
1 suggestion
They
Possible next words: are, have, play
0 suggestions
```

Run ./predictor to read lines interactively. End input with Ctrl+D on Unix.

Rules cover adjacent pronoun and verb pairs, lowercase “i” and a/an with a few sound exceptions. The vocabulary is deliberately small. Complex clauses, acronyms, dialects and ambiguous tenses can produce incorrect suggestions. Use ASCII English lines under 4095 bytes.
