#include<iostream>
#include<random>
#include<ctime>
//过于简单的部分我就不写注释了
int alive[1000],dead[1000],death_rate[1000],generation=0,expectation[1000],total_generation=0;
//如果不放心也可以使用vector数组，想要精确的话可以death_rate改double型
double calculate_Lx(int gen){
	double Lx;
	Lx=static_cast<double>(alive[gen]+alive[gen+1])/2;
	return Lx;
}
double calculate_Tx(int gen,int totalgen){
	double Tx=0;
	for(int i=gen;i<totalgen;i++){
		Tx+=static_cast<double>(alive[i]+alive[i+1])/2;
	}
	return Tx;
}
int main(){
	//需要注意在C++中若没有声明命名空间，则原生库的头文件对应函数调用需要加命名空间（此处为std::）
	//这里是为了适应mt19937随机数生成，故不直接在前面声明以防报错。
	std::cout<<"输入存活个体数：\n";
	std::cin>>alive[generation];
	std::random_device rd;
	std::mt19937 rng(rd());
	std::uniform_int_distribution<int> dist(1, 6); //想要更精确可以改double
	do{
		for(int i=0;i<alive[generation];i++){
			if(dist(rng)%6+1<=death_rate[generation]) dead[generation]++;
		}
		alive[generation]-=dead[generation];
		if(generation!=0)
		std::cout<<"\n第"<<generation<<"代信息：\n存活个体："<<alive[generation]
		<<"，存活率："<<static_cast<double>(alive[generation])/alive[generation-1]
		<<"，死亡个体："<<dead[generation]<<"，理论死亡率："<<death_rate[generation]
		<<"，实际死亡率："<<static_cast<double>(dead[generation])/alive[generation-1]<<"\n==============\n";
		alive[generation+1]=alive[generation],dead[generation+1]=0;
		if(alive[generation]==0) break;
		generation++;
		std::cout<<"输入第"<<generation<<"代死亡率：";
	}while(std::cin>>death_rate[generation]);
	total_generation=generation;
	for(generation=0;generation<=total_generation;generation++){
		if(total_generation==generation){
			alive[generation]=1;
		}
		std::cout<<"第"<<generation<<"代，Lx："<<calculate_Lx(generation)
		<<"，Tx："<<calculate_Tx(generation,total_generation)<<"，预期寿命："
		<<calculate_Tx(generation,total_generation)/alive[generation]<<"\n";
	}
}
