#include<bits/stdc++.h>
using namespace std;
struct Number{
    deque<int> numbers;
    int fuhaowei;
};
Number str2number(string s){
    Number result;
    if(s[0]=='-'){
        result.fuhaowei=1;
        for(int i=1;i<s.size();i++){
            result.numbers.push_front(s[i]-'0');
        }
    }else{
        result.fuhaowei=0;
        for(int i=0;i<s.size();i++){
            result.numbers.push_front(s[i]-'0');
        }
    }
    return result;
}
Number abs(Number &a){
    Number result=a;
    result.fuhaowei=0;
    return result;
}
bool xiaoyu(const Number &a,const Number &b){
    if(a.fuhaowei==0&&b.fuhaowei==1){
        return false;
    }
    if(a.fuhaowei==1&&b.fuhaowei==0){
        return true;
    }
    if(a.numbers.size()!=b.numbers.size()){
        if(a.fuhaowei==0&&b.fuhaowei==0){
            return a.numbers.size()<b.numbers.size();
        }else{
            return a.numbers.size()>b.numbers.size();
        }

    }else{
        for(int i=a.numbers.size()-1;i>=0;i--){
            if(a.numbers[i]<b.numbers[i]){
                if(a.fuhaowei==1){
                    return false;
                }else{
                    return true;
                }
            }else if(a.numbers[i]>b.numbers[i]){
                if(a.fuhaowei==1){
                    return true;
                }else{
                    return false;
                }
            }
        }
    }
    return false;
}
void stand(deque<int> &result){
    while(result.size()>1&&result.back()==0){
        result.pop_back();
    }
}
void stand(Number &a){
    stand(a.numbers);
    if(a.numbers.size()==1&&a.numbers[0]==0){
        a.fuhaowei=0;
    }
}
deque<int> add(deque<int>& a,deque<int>& b){
    deque<int> result;
    int maxlen=max(a.size(),b.size());
    int carry=0;
    for(int i=0;i<maxlen;i++){
        if(i<a.size()){
            carry+=a[i];
        }
        if(i<b.size()){
            carry+=b[i];
        }
        result.push_back(carry%10);
        carry/=10;
    }
    if(carry>0){
        result.push_back(carry);
    }
    stand(result);
    return result;
}
deque<int> sub(deque<int> &a,deque<int> &b){
    deque<int> result;
    int maxlen=max(a.size(),b.size());
    int carry=0;
    for(int i=0;i<maxlen;i++){
        if(i<a.size()){
            carry+=a[i];
        }
        if(i<b.size()){
            carry-=b[i];
        }
        if(carry<0){
            result.push_back(carry+10);
            carry=-1;
        }else{
            result.push_back(carry);
            carry=0;
        }
    }
    stand(result);
    return result;
}
deque<int> smallmul(deque<int> &a,int num){
    deque<int> result;
    int carry=0;
    for(int i=0;i<a.size();i++){
        carry+=num*a[i];
        result.push_back(carry%10);
        carry/=10;
    }
    while(carry>0){
        result.push_back(carry%10);
        carry/=10;
    }
    stand(result);
    return result;
}
deque<int> mul(deque<int> &a,deque<int> &b){
    deque<int> result;
    for(int i=0;i<b.size();i++){
        deque<int> temp=smallmul(a,b[i]);
        for(int j=0;j<i;j++){
            temp.push_front(0);
        }
        result=add(result,temp);
    }
    stand(result);
    return result;
}
void show(Number &a){
    if(a.fuhaowei==1){
        cout<<"-";
    }
    for(int i=a.numbers.size()-1;i>=0;i--){
        cout<<a.numbers[i];
    }
}
Number add(Number &a,Number &b){
    Number result;
    if(a.fuhaowei==0&&b.fuhaowei==0){
        result.fuhaowei=0;
        result.numbers=add(a.numbers,b.numbers);
    }
    if(a.fuhaowei==1&&b.fuhaowei==1){
        result.fuhaowei=1;
        result.numbers=add(a.numbers,b.numbers);
    }
    if(xiaoyu(abs(a),abs(b))){
        if(a.fuhaowei==0&&b.fuhaowei==1){
            result.fuhaowei=1;
            result.numbers=sub(b.numbers,a.numbers);
        }
        if(a.fuhaowei==1&&b.fuhaowei==0){
            result.fuhaowei=0;
            result.numbers=sub(b.numbers,a.numbers);
        }
    }else{
        if(a.fuhaowei==0&&b.fuhaowei==1){
            result.fuhaowei=0;
            result.numbers=sub(a.numbers,b.numbers);
        }
        if(a.fuhaowei==1&&b.fuhaowei==0){
            result.fuhaowei=1;
            result.numbers=sub(a.numbers,b.numbers);
        }
    }
    stand(result);
    return result;
}
Number sub(Number &a,Number &b){
    Number temp=b;
    temp.fuhaowei=(temp.fuhaowei==0)?1:0;
    return add(a,temp);
}
Number mul(Number &a,Number &b){
    Number result;
    result.fuhaowei=((a.fuhaowei)^(b.fuhaowei));
    result.numbers=mul(a.numbers,b.numbers);
    stand(result);
    return result;
}
Number div(Number &a,Number &b){
    Number result;
    result.fuhaowei=((a.fuhaowei)^(b.fuhaowei));
    Number number1=abs(a),number2=abs(b);
    Number now;
    while(!number1.numbers.empty()){
        int k=0;
        now.numbers.push_front(number1.numbers.back());
        number1.numbers.pop_back();
        while(!xiaoyu(now,number2)){
            now=sub(now,number2);
            k++;
        }
        result.numbers.push_front(k);
        stand(now);
    }
    stand(result);
    return result;
}
int main(){
    string s1,s2;
    cin>>s1>>s2;
    Number number1=str2number(s1),number2=str2number(s2);

    Number result;
    char op;
    cin>>op;
    if(op=='+'){
        result=add(number1,number2);
    }else if(op=='-'){
        result=sub(number1,number2);
    }else if(op=='*'){
        result=mul(number1,number2);
    }else if(op=='/'){
        result=div(number1,number2);
    }
    show(result);

}
