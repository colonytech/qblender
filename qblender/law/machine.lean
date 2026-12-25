import glean.speak
open glean

/- the machine's own cursor: where the nest stands and how many instructions are done. an instruction moves the root by what
   it changed, and its way back moves it by the same. no list of old roots is kept. -/
world machine nested where
  registers
    root[k < 1] : u64
    clock[k < 1] : u64

law step(delta) of machine {
  root[0] ^= delta
  clock[0] += 1
}

def main : IO Unit := speak "" machine [step.c]
