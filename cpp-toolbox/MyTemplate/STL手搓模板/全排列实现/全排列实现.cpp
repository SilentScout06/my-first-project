#include<type_traits>
#include<algorithm>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<vector>

using i64=long long;
using ui64=unsigned long long;
#define NOW_TIME std::chrono::system_clock::now().time_since_epoch().count()

namespace FastIO{
	const char sep=' ';
	template<typename R>
	typename std::enable_if<std::is_integral<R>::value, R>::type
	re(){
		R a=0;bool neg=0;
		int ch=getchar();
		for(;(ch!='-')&&(ch<'0'||ch>'9');ch=getchar());
		if(ch=='-'){
			neg=1;
			ch=getchar();
		}
		for(;ch>='0'&&ch<='9';ch=getchar())
			a=(a<<3)+(a<<1)+(ch^48);
		return neg? (-a):a;
	}
	template<typename W>
	typename std::enable_if<std::is_integral<W>::value>::type
	wr(W n){
		ui64 u=n<0? (putchar('-'),(ui64)(-n)):(ui64)n;
		char a[50];
		int top=0;
		do{
			a[top++]=(u%10)^48;
			u/=10;
		}while(u);
		while(top)
			putchar(a[--top]);
	}
	inline void wr(const char* s){
		while(*s)
			putchar(*s++);
	}
	inline void wr(const std::string& s){
		wr(s.c_str());
	}
	inline void wrln(){
		putchar('\n');
	}
	inline void wr(char c){
		putchar(c);
	}
	template<typename W>
	void wrln(W n){
		wr(n);
		putchar('\n');
	}
	template<typename W,typename... Args>
	void wr(W n,Args... args){
		wr(n);
		putchar(sep);
		wr(args...);
	}
	template<typename W,typename... Args>
	void wrln(W n,Args... args){
		wr(n,args...);
		putchar('\n');
	}
}
namespace MyPermutation{
	template<typename Type>
	bool next_permutation(Type first,Type last){
		if(first==last) // 空区间
			return 0;
		Type i=last;
		if(first==--i) //元素只有一个
			return 0;
		while(1){
			Type i1=i;
			--i;
			if(*i<*i1){ // 1. 找到相邻的升序对,即*i<*(i+1)
				Type j=last;
				while(!(*i<*(--j))); // 2. 从右往左找第一个 > *i 的元素
				std::iter_swap(i,j); // 3. 交换
				std::reverse(i1,last); // 4. 反转后缀
				return 1;
			}
			if(i==first){ // 已经是最大排列
				std::reverse(first,last);
				// 翻回最小排列
				return 0;
			}
		}
	}
	template<typename Type>
	bool prev_permutation(Type first,Type last){
		if(first==last)
			return 0;
		Type i=last;
		if(first==--i)
			return 0;
		while(1){
			Type i1=i;
			--i;
			if(*i>*i1){ // 1. 找到相邻的降序对 *i>*(i+1)
				Type j=last;
				while(!(*i>*(--j))); // 2. 从右往左找第一个 < *i 的元素
				std::iter_swap(i,j);
				std::reverse(i1,last);
				return 1;
			}
			if(i==first){
				std::reverse(first,last);
				return 0;
			}
		}
	}
}
using namespace FastIO;
//using namespace MyPermutation;
int main(){
	std::mt19937 gen(NOW_TIME);
	std::uniform_int_distribution<int> d1(2,6);
	int n=d1(gen);
	std::vector<int> a(n);
	for(int i=0;i<n;++i) a[i]=i+1;
	do{
		for(int i=0;i<n;++i)
			wr(a[i],",");
		wrln();
	}while(MyPermutation::next_permutation(a.begin(),a.end()));
	wrln();
	for(int i=0;i<n;++i) a[i]=n-i;
	do{
		for(int i=0;i<n;++i)
			wr(a[i],",");
		wrln();
	}while(MyPermutation::prev_permutation(a.begin(),a.end()));
	return 0;
}
