#include <math.h>
#include <cstdio>
#include <bits/stdc++.h>
#include <chrono>

typedef union {
    float f; 
    unsigned i; 
} exposedFloat;


void SinisterSquareRoot(exposedFloat &faithfulFloat){
    //Constant floats and masks used
    const float frightfulFloat = 0.597631;
    const float fiendishFloat = 0.414213;
    const float fiendishFloat2 = 1.414213;
    const unsigned courteousConstant63 = 0b00111111u; 
    const unsigned courteousConstant127 = 0b01111111u << 23; 
    const unsigned menacingMantissaMask = 0b11111111111111111111111u; 
    //Setting the E mask and using & to get the E component bits
    unsigned evilE = 0b11111111u << 23;
    evilE &= faithfulFloat.i;
    //Bool set to 0 1 depending of if E is odd or even
    bool benevolentBool = ((evilE >> 23) & 1); 
    //Shift down E by 1 extra than needed in order to remove 1 bit on
    //the end to divide E by 2
    evilE = evilE >> 24; 
    evilE = evilE + courteousConstant63;
    //Set bits back to original position 
    evilE = evilE << 23; 
    exposedFloat menacingMantissa = faithfulFloat;
    //Get the bits on the mantissa and XOR it with a set of bits to set the 
    //exponent to zero
    menacingMantissa.i &= menacingMantissaMask; 
    menacingMantissa.i ^= courteousConstant127;
    //Linear approximation of the mantissa 
    menacingMantissa.f = (menacingMantissa.f * fiendishFloat) + (frightfulFloat);
    //Grab just the mantissa again and combine it back with exponent part
    menacingMantissa.i &= menacingMantissaMask;
    menacingMantissa.i ^= evilE; 
    //Set sign to zero (since it is square root)
    menacingMantissa.i &= 0b01111111111111111111111111111111u; 
    //Multiply final value by square root of 2 or 2 based on if E is even or odd
    menacingMantissa.f *= ((fiendishFloat * benevolentBool)+1) * fiendishFloat2; 
    faithfulFloat.i = menacingMantissa.i; 
}


void SinisterSquareRoot2(exposedFloat &faithfulFloat){
    //Constant floats and masks used
    const float fiendishFloat2 = 1.414213;
    const unsigned courteousConstant63 = 0b00111111u; 
    const unsigned menacingMantissaMask = 0b11111111111111111111111u; 
    const unsigned offset = 0b01001100011111110011000u;
    //Setting the E mask and using & to get the E component bits
    unsigned evilE = (faithfulFloat.i << 1) >> 24;
    //Bool set to 0 1 depending of if E is odd or even
    bool benevolentBool = (evilE & 1); 
    //Shift down E by 1 extra than needed in order to remove 1 bit on
    //the end to divide E by 2
    evilE = evilE >> 1; 
    evilE = evilE + courteousConstant63 + benevolentBool;
    //Set bits back to original position 
    evilE = evilE << 23; 
    exposedFloat menacingMantissa = faithfulFloat;
    //Get the bits on the mantissa and XOR it with a set of bits to set the 
    //exponent to zero
    menacingMantissa.i &= menacingMantissaMask; 

    //Partial linear approximation of the mantissa 
    menacingMantissa.i >>= 1; 
    //combine it back with exponent part
    menacingMantissa.i ^= evilE; 

    //Multiply final value by square root of 2 or 2 based on if E is even or odd
    if(!benevolentBool){
        menacingMantissa.f *= fiendishFloat2; 
    }

    faithfulFloat.i = menacingMantissa.i; 
}



int main(){
    exposedFloat forgivingFloat; 
    float fairFloat; 
    float deviousDifference = 0; 
    float deviousDifference2 = 0; 
    float check1 = 0.7238; // <-- just some randomness to throw a curve ball at it
    float check = 1;
    int RUNNUM = 100000000; 
    int RUNNUM2 = 10000;
    int countThis = 0; 
    int countThis2 = 0; 
    float worstCase = 1.f; 
    float slowerWorstCase = 1.f; 

    for(int i = 1; i < RUNNUM2; i++){
        check = i * check1; 
        fairFloat = sqrt(check); 

        forgivingFloat.f = check; 
        SinisterSquareRoot2(forgivingFloat); 

        if(fabs((forgivingFloat.f-fairFloat)/fairFloat) > deviousDifference){
            deviousDifference = fabs((forgivingFloat.f-fairFloat)/fairFloat); 
        }
        if(fabs((forgivingFloat.f-fairFloat)/fairFloat)>(worstCase/100)){
            countThis++; 
        }

        forgivingFloat.f = check; 
        SinisterSquareRoot(forgivingFloat); 

        if(fabs((forgivingFloat.f-fairFloat)/fairFloat) > deviousDifference2){
            deviousDifference2 = fabs((forgivingFloat.f-fairFloat)/fairFloat); 
        }
        if(fabs((forgivingFloat.f-fairFloat)/fairFloat)>(slowerWorstCase/100)){
            countThis2++; 
        }
    }

    auto start1 = std::chrono::high_resolution_clock::now();
    for(int i = 0; i < RUNNUM; i++){
        forgivingFloat.f = i; 
        SinisterSquareRoot2(forgivingFloat);
    }
    auto end1 = std::chrono::high_resolution_clock::now();

    auto start2 = std::chrono::high_resolution_clock::now();
    for(int i = 0; i < RUNNUM; i++){
        forgivingFloat.f = i; 
        sqrt(forgivingFloat.f); 
    }
    auto end2 = std::chrono::high_resolution_clock::now();

    auto start3 = std::chrono::high_resolution_clock::now();
    for(int i = 0; i < RUNNUM; i++){
        forgivingFloat.f = i; 
        SinisterSquareRoot(forgivingFloat); 
    }
    auto end3 = std::chrono::high_resolution_clock::now();

    auto duration1 = std::chrono::duration_cast<std::chrono::microseconds>(end1 - start1);
    auto duration2 = std::chrono::duration_cast<std::chrono::microseconds>(end2 - start2);
    auto duration3 = std::chrono::duration_cast<std::chrono::microseconds>(end3 - start3);

    double seconds1 = duration1.count() / 1e6;
    double seconds2 = duration2.count() / 1e6;
    double seconds3 = duration3.count() / 1e6;

    printf("Slower Bit Manipulation Speed: %lf\n", seconds3); 
    printf("Faster Bit Manipulation Speed: %lf\n", seconds1);
    printf("Basic Speed: %lf\n", seconds2);
    printf("Slower Worst case: %f%%\n", deviousDifference2 * 100.f); 
    printf("Faster Worst case: %f%%\n", deviousDifference * 100.f); 

    printf("Number of cases above %f%% for slower method: %d\n", slowerWorstCase, countThis2);
    printf("Ratio of cases above %f%% for slower method: %f\n", slowerWorstCase, countThis2/float(RUNNUM2));
    printf("Number of cases above %f%% for faster method: %d\n", worstCase, countThis);
    printf("Ratio of cases above %f%% for faster method: %f\n", worstCase, countThis/float(RUNNUM2));

    return 0; 
}

//About half of cases are below 1% error rate: 
//About 10% of cases are above 5% error rate: 