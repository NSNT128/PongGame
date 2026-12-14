//The following code uses "Introduction to DTEK-V Hardware Performance Counters" as a reference.
//coded by Plumberboy25


int gameLoop();
int print_dec(unsigned int);
extern void print(const char *);

void counterReset(){
    asm volatile ("csrw mcycle, x0");
    asm volatile ("csrw minstret, x0");
    //memory instructions
    asm volatile ("csrw mhpmcounter3, x0");
    //I cache misses
    asm volatile ("csrw mhpmcounter4, x0"); 
    //D cache misses
    asm volatile ("csrw mhpmcounter5, x0"); 
     //I cache stalls
    asm volatile ("csrw mhpmcounter6, x0");
    //D cache stalls
    asm volatile ("csrw mhpmcounter7, x0"); 
    //data hazard stalls
    asm volatile ("csrw mhpmcounter8, x0");
    //ALU stalls
    asm volatile ("csrw mhpmcounter9, x0"); 
}

void counterPrint(void) {
    unsigned int cycles, instr, mem_inst, icache_miss, dcache_miss, icache_stall, dcache_stall, hazard_stall, alu_stall;

//reads all the counters and saves them as variables
    asm volatile ("csrr %0, mcycle"       : "=r"(cycles));
    asm volatile ("csrr %0, minstret"     : "=r"(instr));
    asm volatile ("csrr %0, mhpmcounter3" : "=r"(mem_inst));
    asm volatile ("csrr %0, mhpmcounter4" : "=r"(icache_miss));
    asm volatile ("csrr %0, mhpmcounter5" : "=r"(dcache_miss));
    asm volatile ("csrr %0, mhpmcounter6" : "=r"(icache_stall));
    asm volatile ("csrr %0, mhpmcounter7" : "=r"(dcache_stall));
    asm volatile ("csrr %0, mhpmcounter8" : "=r"(hazard_stall));
    asm volatile ("csrr %0, mhpmcounter9" : "=r"(alu_stall));

//prints each counter
    print("\nperformance counters:\n");
    print("mcycle (cycle): "); print_dec(cycles);       
    print("\n");
    print("minstret (instruction): "); print_dec(instr);        
    print("\n");
    print("mhpm3 (memory instruction): "); print_dec(mem_inst);     
    print("\n");
    print("mhpm4 (i-cache miss): "); print_dec(icache_miss);  
    print("\n");
    print("mhpm5 (d-cache miss): "); print_dec(dcache_miss);  
    print("\n");
    print("mhpm6 (i-cache stall): "); print_dec(icache_stall); 
    print("\n");
    print("mhpm7 (d-cache stall): "); print_dec(dcache_stall); 
    print("\n");
    print("mhpm8 (hazard stall): "); print_dec(hazard_stall); 
    print("\n");
    print("mhpm9 (alu stall): "); print_dec(alu_stall);    
    print("\n");
}
