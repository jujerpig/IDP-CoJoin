#pragma once

template<typename BigInt>
void powm(BigInt& src, const BigInt& base, const BigInt& exp, const BigInt& mod){
    src = base.powm(exp,mod);
}

template<typename EC_point, typename BigInt>
void EC_Dot_Mul(EC_point & srcp, const EC_point& p, const BigInt &num){
    srcp = p * num;
}

template<typename BigInt>
void mul(BigInt& src, const BigInt& n1, const BigInt& n2){
    src = n1 * n2;
}

template<typename BigInt>
void mod(BigInt& src, const BigInt& n, const BigInt& mod){
    src = n.mod(mod);
}

