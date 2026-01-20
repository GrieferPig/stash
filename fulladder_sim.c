#include <stdio.h>
#include <stdint.h>

uint8_t full_adder_bit(uint32_t *result, uint32_t a, uint32_t b, uint8_t cin, uint8_t bitn){
	uint32_t bita = a >> bitn;
	uint32_t bitb = b >> bitn;
	uint8_t s = bita ^ bitb ^ cin;
	uint8_t cout = (bita & bitb) | (bita & cin) | (bitb & cin);
	*result &= ~(1 << bitn);
	*result |= (s << bitn);
	return cout;
}

uint8_t full_adder_4bit(uint32_t *result, uint32_t a, uint32_t b, uint8_t cin, uint8_t bitn){
	uint8_t c = cin;
	for (int i = bitn; i < bitn + 4; i++){
		c = full_adder_bit(result, a, b, c, i);
	}
	return c;
}

void verify(uint32_t a, uint32_t b, uint32_t s, uint8_t cout){
	uint32_t corr_s, corr_cout;
        uint64_t corr_s_64b;
        corr_s = a + b;
        corr_s_64b = (uint64_t)a + (uint64_t) b;
        corr_cout = corr_s_64b > 0xffffffff ? 1 : 0;
        char * yes = "Correct";
        char * no = "Incorrect";
	printf("Sum? %s, Cout? %s\n", corr_s == s ? yes : no, corr_cout == cout ? yes : no);
}

void main(char* argv){
	uint32_t a, b, res;
	uint8_t c;
	a = 0xdeadbeef;
	b = 0x5a5a5a5a;
	c = 0;
	res = 0;
	for (int i = 0; i < 32; i+=4.){
		c = full_adder_4bit(&res, a, b, c, i);
	}
	printf("a = %02x, b = %02x, res = %02x, overflow? %s\n", a, b,res, c ? (char*) "yes" : (char*)"no");	uint16_t corr_s_16b;

	verify(a,b,res,c);
}

