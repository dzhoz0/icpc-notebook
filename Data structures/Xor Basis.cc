struct XorBasis{
    static constexpr int LIM = 60;
    ll b[LIM]{};
    int sz = 0;
    bool insert(ll x){ // 1 if x is useful
        for(int i=LIM - 1; i>=0; i--){
            if(!((x >> i) & 1)) continue;
            if(!b[i]){
                b[i] = x;
                sz++;
                return 1;
            }
            x ^= b[i];
        }
        return 0;
    }
    bool can_form(ll x) const {
        for(int i=LIM - 1; i>=0; i--) if((x >> i) & 1) x ^= b[i];
        return x == 0;
    }
    ll max_xor(ll x=0) const {
        for(int i=LIM - 1; i>=0; i--) if((x ^ b[i]) > x) x ^= b[i];
        return x;
    }
    ll min_xor(ll x) const {
        for(int i=LIM - 1; i >= 0; i--) if((x ^ b[i]) < x) x ^= b[i];
        return x;
    }
    ll count() const {
        return 1LL << sz;
    }
    ll kth(ll k) const { //1-indexed
        if(k > count()) return -1;
        ll ans = 0;
        int rem = sz;
        k--;
        for(int i=LIM - 1; i>=0; i--){
            if (!b[i]) continue;
            rem--;
            ll half = 1LL << rem;
            if(k >= half){
                if(!((ans >> i) & 1)) ans ^= b[i];
                k -= half;
            }
            else if((ans >> i) & 1) ans ^= b[i];
        }
        return ans;
    }
    void merge(const XorBasis& other){
        for(int i=0; i<LIM; i++) if(other.b[i]) insert(other.b[i]);
    }
}
