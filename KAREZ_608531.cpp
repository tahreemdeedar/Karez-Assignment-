#include <iostream>
#include <iomanip>
using namespace std;

const int MAX_MOHALLAS = 20;
const int CODE_LEN = 7;
const int MAX_REQUESTS = 20;
const int MAX_ROWS = 30;
const int MAX_COLS = 30;
const int MAX_BASINS = 60;
const int MAX_RES = 20;
const int MAX_PIPES = 200;
const long long WALK_MOD = 1000003;
const int MAX_REPORT = 2500;
const int SMS_LEN = 160;
const long long HASH_MOD = 1000000007;
const int MAX_LINE = 101;
const int MAX_WORDS = 10;

//computes parameters using cmsid
void computeParams(int id, int &N, int &PCT, int &VAR, int &M, int &Q,
                   int &R, int &C, int &SM, int &DIR, int &KW, int &KB, int &NR, int &K) {
     N   = 12 + id % 7;
     PCT = 40 + id % 31;
     VAR = id % 2;
     M   = 10 + id % 6;
     Q   = 12000 + 500 * (id % 13);
     R   = 12 + id % 5;
     C   = 16 + (id / 10) % 7;
     SM  = 5 + (id / 100) % 3;
     DIR = id % 8;
     KW  = 2 + (id / 1000) % 3;
     KB  = 3 + (id / 10000) % 4;
     NR  = 6 + (id / 7) % 3;
     K   = 20 + id % 11;
}
//prints parametrs
void printParams(int id, int N, int PCT, int VAR, int M, int Q,
                 int R, int C, int SM, int DIR, int KW, int KB, int NR, int K) {
    cout << "ID: " << id << endl;
    cout << "N   = " << N   << endl;
    cout << "PCT = " << PCT << endl;
    cout << "VAR = " << VAR << endl;
    cout << "M   = " << M   << endl;
    cout << "Q   = " << Q   << endl;
    cout << "R   = " << R   << endl;
    cout << "C   = " << C   << endl;
    cout << "SM  = " << SM  << endl;
    cout << "DIR = " << DIR << endl;
    cout << "KW  = " << KW  << endl;
    cout << "KB  = " << KB  << endl;
    cout << "NR  = " << NR  << endl;
    cout << "K   = " << K   << endl << endl;
}

//the next random number (state * 48271 % 2147483647)
long long nextRandom( long long &state){
   		state = (state * 48271) % 2147483647;
   		return state;
	   }
	   
//a random number between lo and hi
long long rnd(long long &state, long long lo, long long hi){
 		return lo + nextRandom(state) % (hi - lo + 1);
	 }
	 

//set the starting number for a part (ID *10 + P) then skip ten numbers
void startPart(long long &state,int id, int p){
         state = (long long)id * 10 + p;
    		 for (int i = 0; i < 10; i++) {
        	 nextRandom(state);
    }
}

//mohalla type, size and demand (litres per unit)
void mohallaType(int t, char &type, int &typeNum, int &minSize, int &maxSize, int &litresPerUnit) {
    if (t<= 8) {
        type = 'H'; typeNum = 1; minSize = 50; maxSize = 400; litresPerUnit = 120;
    } else if (t <= 20) {
        type = 'S'; typeNum = 2; minSize = 200; maxSize = 1500; litresPerUnit = 20;
    } else if (t <= 40) {
        type = 'F'; typeNum = 4; minSize = 5; maxSize = 60; litresPerUnit = 3000;
    } else {
        type = 'R'; typeNum = 3; minSize = 300; maxSize = 6000; litresPerUnit = 75;
    }
}

//unique mohalla code
void genCode(long long &state, const char codes[][CODE_LEN], int count, char outCode[CODE_LEN]) {
    bool duplicate = true;
    while (duplicate) {
        char L1 = char('A' + rnd(state, 0, 25));
        char L2 = char('A' + rnd(state, 0, 25));
        int num = (int)rnd(state, 100, 999);

        outCode[0] = L1;
        outCode[1] = L2;
        outCode[2] = '-';
        outCode[3] = char('0' + (num / 100));
        outCode[4] = char('0' + (num / 10) % 10);
        outCode[5] = char('0' + (num % 10));
        outCode[6] = '\0';

        duplicate = false;
        for (int i = 0; i < count; i++) {
        	bool same = true;
        for (int k = 0; k <6;k++){
		    if (codes[i][k] != outCode[k]) {
                same = false;
                break;
            }
        }
   		    if (same) {
                duplicate = true;
                break;
	}
}
}
}
void sig(long long &s, long long val) {
    s = (s * 31 + val) % HASH_MOD;
}

//build all N mohallas and P1 signature
void createMohallas(int ID, int N, char type[], int typeNum[MAX_MOHALLAS],
                    int size[], char codes[][CODE_LEN], int LR[], int LC[],
                    long long demand[],long long &totalDemand, long long &sig1) {
    long long state;
    startPart(state, ID, 1);
    int minSize, maxSize, litresPerUnit, t;
    totalDemand = 0;
	sig1 = 0;

    for (int i = 0; i < N; i++) {
    	t = rnd(state, 1, 100);
    	mohallaType(t, type[i], typeNum[i],minSize, maxSize, litresPerUnit);
    	size[i] = rnd(state, minSize, maxSize);
    	genCode(state, codes, i, codes[i]);
    	LR[i] = rnd(state, 0, 99);
		LC[i] = rnd(state, 0, 99);	
		demand[i] = (long long)size[i] * litresPerUnit;
		totalDemand += demand[i];
        sig(sig1, typeNum[i]);
        sig(sig1, size[i]);
        for (int k = 0; k < 6; k++) {
            sig(sig1, (long long)codes[i][k]);
        }
        sig(sig1, LR[i]);
        sig(sig1, LC[i]);
        sig(sig1, demand[i]);
    }
    sig(sig1, totalDemand);
    }
//print the mohalllas code,type,size,demand,ocation
    void printMohallas(int N, const char type[], const char codes[][CODE_LEN], const int size[],
                   const int LR[], const int LC[], const long long demand[],
                   long long totalDemand, long long sig1) {
    cout << "No  Code    Type  Size   Demand      Location" << endl;
	for (int i = 0; i < N; i++) {
        cout << setw(2) << (i + 1) << "  " << codes[i] << "  " << type[i]
             << "     " << setw(5) << size[i] << "  " << setw(10) << demand[i]
             << "  (" << LR[i] << ", " << LC[i] << ")" << endl;
    }

    char types[4] = {'H', 'S', 'R', 'F'};
	cout << "Summary by type:" << endl;
    for (int t = 0; t < 4; t++) {
        int count = 0;
        long long typeDemand = 0;
        for (int i = 0; i < N; i++) {
            if (type[i] == types[t]) {
                count++;
                typeDemand += demand[i];
            }
        }
        cout << "  " << types[t] << ": " << count << " mohallas, demand = " << typeDemand << endl;
    }
    cout << "Total demand D = " << totalDemand << endl;
    cout << "P1 SIGNATURE = " << sig1 << endl << endl;
}

//run part zero and print P0 signature
long long runPart0(int id){    
     int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
     computeParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);
   	 
	 printParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);

	 long long s = 0;
     
	 sig(s, N);
     sig(s, PCT);
     sig(s, VAR);
     sig(s, M);
     sig(s, Q);
     sig(s, R);
     sig(s, C);
     sig(s, SM);
     sig(s, DIR);
     sig(s, KW);
     sig(s, KB);
     sig(s, NR);
     sig(s, K);
     
     cout << "P0 SIGNATURE = " << s << endl; 
	 cout << endl;
	 return s;
}

//total water
long long computeV(long long D, int PCT){ 
long long V;
V = D * PCT/100; 
return V; }

//order of mohallas for policy A
void buildOrderA(int N, int VAR, const int typeNum[],
                 const long long demand[], int orderA[]) {

    for (int i = 0; i < N; i++) {
        orderA[i] = i;
    }

    for (int i = 0; i < N - 1; i++) {
        int best = i;

        for (int j = i + 1; j < N; j++) {

            int a = orderA[j];
            int b = orderA[best];

            // First: sort by type (H, S, R, F)
            if (typeNum[a] < typeNum[b]) {
                best = j;
            }
            else if (typeNum[a] == typeNum[b]) {

                // VAR = 1: descending demand
                // VAR = 0: ascending demand
                if (VAR == 1 && demand[a] > demand[b]) {
                    best = j;
                }
                else if (VAR == 0 && demand[a] < demand[b]) {
                    best = j;
                }
                else if (demand[a] == demand[b] && a < b) {
                    best = j;
                }
            }
        }

        int temp = orderA[i];
        orderA[i] = orderA[best];
        orderA[best] = temp;
    }
}

//Share water by policy A
void DistributeWaterA(int N, long long V, const long long demand[],
                      const int orderA[], long long shareA[]) {
    for (int i = 0; i < N; i++){
	shareA[i] = 0;
}
    long long left = V;
    for (int k = 0; k < N; k++) {
    int index = orderA[k];
    if (left >= demand[index]) {
        shareA[index] = demand[index];
        left = left - demand[index];
    } else {
        shareA[index] = left;
        left = 0;
    }
}
}

//Share water by policy B
void DistributeWaterB(int N, long long V, const long long demand[],
                      long long totalDemand, long long shareB[]) {
    long long rem[MAX_MOHALLAS];
    long long sumBase = 0;

    for (int i = 0; i < N; i++) {
        shareB[i] = V * demand[i] / totalDemand;
        rem[i] = V * demand[i] % totalDemand;
        sumBase += shareB[i];
    }

    long long left = V - sumBase;
    bool extra[MAX_MOHALLAS];
for (int i = 0; i < N; i++) extra[i] = false;

for (int round = 0; round < left; round++) {
    int best = -1;
    for (int i = 0; i < N; i++) {
        if (!extra[i] && (best == -1 || rem[i] > rem[best])) {
            best = i;
        }
    }
    shareB[best] = shareB[best] + 1;
    extra[best] = true;
}
}

//fairness measures
void computeMeasures(int N, const long long demand[], const long long share[],
                     int &FULL, int &ZERO, long long &MINP, long long &AVGP) {
    FULL = 0;
    ZERO = 0;
    MINP = 100;
    long long sumPercent = 0;

    for (int i = 0; i < N; i++) {
        long long p = share[i] * 100 / demand[i];
        if (share[i] == demand[i]) FULL++;
        if (share[i] == 0) ZERO++;
        if (p < MINP) MINP = p;
        sumPercent += p;
    }
    AVGP = sumPercent / N;
}

//percent per type, helper to C
void giveByPercent(int N, int wantedType, int percent, const int typeNum[],
                   const long long demand[], long long &left, long long shareC[]) {
for (int i = 0; i < N; i++) {
    if (typeNum[i] == wantedType) {
        long long want = demand[i] * percent / 100;
        long long need = want - shareC[i];
        if (left >= need) {
            shareC[i] += need;
            left -= need;
        } else {
            shareC[i] += left;
            left = 0;
        }
    }
}
}

//share water by pollicy C
void DistributeWaterC(int N, long long V, const int typeNum[],
                      const long long demand[], long long shareC[]) {
long long left = V;
for (int i = 0; i < N; i++) {
    shareC[i] = demand[i] * 10 / 100;
    left = left - shareC[i];
}

    for (int i = 0; i < N; i++) {
        if (typeNum[i] == 1) {
            long long need = demand[i] - shareC[i];
            if (left >= need) {
                shareC[i] += need;
                left -= need;
            } else {
                shareC[i] += left;
                left = 0;
            }
        }
    }
    bool supplied[MAX_MOHALLAS];
	for (int i = 0; i < N; i++) supplied[i] = false;
	for (int round = 0; round < N; round++) {
    int smallest = -1;
    for (int i = 0; i < N; i++) {
        if (typeNum[i] == 4 && !supplied[i]) {
            if (smallest == -1 || demand[i] < demand[smallest]) {
                smallest = i;
            }
        }
    }
    if (smallest == -1) break;
    long long need = demand[smallest] - shareC[smallest];
	if (left < need) break;
	shareC[smallest] += need;
	left = left - need;
	supplied[smallest] = true;
}
giveByPercent(N, 2, 80, typeNum, demand, left, shareC);
giveByPercent(N, 3, 80, typeNum, demand, left, shareC);
}

//sort the demnads
void sortDemands(int N, const long long demand[], long long sorted[]) {
    for (int i = 0; i < N; i++) sorted[i] = demand[i];

    for (int i = 0; i < N - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < N; j++) {
            if (sorted[j] < sorted[min_idx]) {
                min_idx = j;
            }
        }
        long long temp = sorted[i];
        sorted[i] = sorted[min_idx];
        sorted[min_idx] = temp;
    }
}


// binary search
int binaryCount(int N, const long long sorted[], long long X, int &comparisons) {
    int lo = 0, hi = N;
    comparisons = 0;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        comparisons++;
        if (sorted[mid] <= X) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

//linear search
int linearCount(int N, const long long sorted[], long long X, int &comparisons) {
    int pos = 0;
    comparisons = 0;
    while (pos < N) {
        comparisons++;
        if (sorted[pos] > X) break;
        pos = pos + 1;
    }
    return pos;
}

//run both searches 
void runSearches(int N, long long V, const long long demand[], long long &sig2) {
    long long sorted[MAX_MOHALLAS];
    sortDemands(N, demand, sorted);
    long long X[3] = {V / N, 50000, 250000};
    for (int q = 0; q < 3; q++) {
        int binComps, linComps;
        int binAns = binaryCount(N, sorted, X[q], binComps);
        int linAns = linearCount(N, sorted, X[q], linComps);
        cout << "X" << q + 1 << " = " << X[q] << ": binary " << binAns
             << " (" << binComps << "), linear " << linAns
             << " (" << linComps << ")" << endl;
        sig(sig2, X[q]);
        sig(sig2, binAns);
        sig(sig2, binComps);
        sig(sig2, linComps);
    }
}

//chedcdck if two texts are exactly the same
bool sameText(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

//run part 2, find v,run policies a,b,c and the searches
void runPart2(int N, int PCT, int VAR, const int typeNum[],
              const long long demand[], long long totalDemand) {
      long long V = computeV(totalDemand, PCT);
    cout << "V = " << V << endl;

    int orderA[MAX_MOHALLAS];
    buildOrderA(N, VAR, typeNum, demand, orderA);
    for (int i = 0; i < N; i++) {
        cout << orderA[i] + 1 << " ";
    }
    cout << endl;

    long long shareA[MAX_MOHALLAS];
    DistributeWaterA(N, V, demand, orderA, shareA);
    for (int i = 0; i < N; i++) {
        cout << shareA[i] << " ";
    }
    cout << endl;

    long long shareB[MAX_MOHALLAS];
	DistributeWaterB(N, V, demand, totalDemand, shareB);
	cout << shareB[0] << endl;
	
	int fullA, zeroA, fullB, zeroB;
	long long minA, avgA, minB, avgB;
	computeMeasures(N, demand, shareA, fullA, zeroA, minA, avgA);
	computeMeasures(N, demand, shareB, fullB, zeroB, minB, avgB);
	cout << "A: " << fullA << " " << zeroA << " " << minA << " " << avgA << endl;
	cout << "B: " << fullB << " " << zeroB << " " << minB << " " << avgB << endl;
	long long shareC[MAX_MOHALLAS];
	DistributeWaterC(N, V, typeNum, demand, shareC);
	for (int i = 0; i < N; i++) cout << shareC[i] << " ";
	cout << endl;
	int fullC, zeroC;
	long long minC, avgC;
	computeMeasures(N, demand, shareC, fullC, zeroC, minC, avgC);
	cout << "C: " << fullC << " " << zeroC << " " << minC << " " << avgC << endl;
		long long sig2 = 0;
	sig(sig2, V);
	for (int i = 0; i < N; i++) sig(sig2, shareA[i]);
	for (int i = 0; i < N; i++) sig(sig2, shareB[i]);
	sig(sig2, fullA); sig(sig2, zeroA); sig(sig2, minA); sig(sig2, avgA);
	sig(sig2, fullB); sig(sig2, zeroB); sig(sig2, minB); sig(sig2, avgB);
	runSearches(N, V, demand, sig2);
	cout << "P2 SIGNATURE = " << sig2 << endl;
}

//void to long long later
void runPart1(int id) {
    int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
    computeParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);

    char type[MAX_MOHALLAS];
    char codes[MAX_MOHALLAS][CODE_LEN];
    int typeNum[MAX_MOHALLAS], size[MAX_MOHALLAS];
    int LR[MAX_MOHALLAS], LC[MAX_MOHALLAS];
    long long demand[MAX_MOHALLAS];
    long long totalDemand = 0, sig1 = 0;

    createMohallas(id, N, type, typeNum, size, codes, LR, LC,
                   demand, totalDemand, sig1);
    printMohallas(N, type, codes, size, LR, LC, demand, totalDemand, sig1);
}

int textToNumber(const char s[], int start) {
    int value = 0;
    int i = start;
    while (s[i] == ' ') i++;
    while (s[i] >= '0' && s[i] <= '9') {
        value = value * 10 + (s[i] - '0');
        i++;
    }
    return value;
}

//SHARE commnad, make mohallas then run part 2 
void runShare(int id) {
    int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
    computeParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);
    char type[MAX_MOHALLAS];
    char codes[MAX_MOHALLAS][CODE_LEN];
    int typeNum[MAX_MOHALLAS], size[MAX_MOHALLAS];
    int LR[MAX_MOHALLAS], LC[MAX_MOHALLAS];
    long long demand[MAX_MOHALLAS];
    long long totalDemand = 0, sig1 = 0;
    createMohallas(id, N, type, typeNum, size, codes, LR, LC,
                   demand, totalDemand, sig1);
    runPart2(N, PCT, VAR, typeNum, demand, totalDemand);
}

// Part 3

//makes M requests (litres, priority) from the Part 3 seed
void createRequests(int id, int M, long long s[], int p[]) {
    long long state;
    startPart(state, id, 3);
    for (int j = 0; j < M; j++) {
        s[j] = rnd(state, 10, 90) * 100;
        p[j] = (int)rnd(state, 1, 9);
    }
}

//for each request, sum of the requests after it 
void buildRem(int M, const int p[], int remP[]) {
    remP[M] = 0;
    for (int i = M - 1; i >= 0; i--) {
        remP[i] = remP[i + 1] + p[i];
    }
}

//sets up searchTanker and returns best group, litres, priority, calls
void searchTanker(int idx, int M, long long Q, const long long s[], const int p[],
                  const int remP[], int version, long long curLitres, int curPrio,
                  int curTaken[], long long &bestLitres, int &bestPrio,
                  int bestTaken[], long long &calls) {
    calls++;
    if (version == 3 && curPrio + remP[idx] < bestPrio) {
        return;
    }
    if (idx == M) {
        if (curLitres <= Q) {
            if (curPrio > bestPrio || (curPrio == bestPrio && curLitres < bestLitres)) {
                bestPrio = curPrio;
                bestLitres = curLitres;
                for (int i = 0; i < M; i++) {
                    bestTaken[i] = curTaken[i];
                }
            }
        }
        return;
    }
    if (version == 1 || curLitres + s[idx] <= Q) {
        curTaken[idx] = 1;
        searchTanker(idx + 1, M, Q, s, p, remP, version,
                     curLitres + s[idx], curPrio + p[idx],
                     curTaken, bestLitres, bestPrio, bestTaken, calls);
        curTaken[idx] = 0;
    }
    searchTanker(idx + 1, M, Q, s, p, remP, version,
                 curLitres, curPrio, curTaken, bestLitres, bestPrio, bestTaken, calls);
}

//seach and give back the best group
void solveTanker(int M, long long Q, const long long s[], const int p[],
                 int version, long long &bestLitres, int &bestPrio,
                 int bestTaken[], long long &calls) {
    int remP[MAX_REQUESTS + 1];
    int curTaken[MAX_REQUESTS];
    for (int i = 0; i < M; i++) {
        curTaken[i] = 0;
        bestTaken[i] = 0;
    }
    buildRem(M, p, remP);
    bestLitres = 0;
    bestPrio = 0;
    calls = 0;
    searchTanker(0, M, Q, s, p, remP, version, 0, 0,
                 curTaken, bestLitres, bestPrio, bestTaken, calls);
}


//prints chosen request numbers, litres, priority
void printGroup(int M, const int taken[], long long litres, int prio) {
    bool first = true;
    for (int i = 0; i < M; i++) {
        if (taken[i] == 1) {
            if (!first) {
                cout << ", ";
            }
            cout << (i + 1);
            first = false;
        }
    }
    if (first) {
        cout << "none";
    }
    cout << " (" << litres << " litres, priority " << prio << ")";
}

//P3 signature from requests, best groups, call counts
long long computeSig3(int M, const long long s[], const int p[], const int tak3[],
                      int prio3, long long lit3, long long calls1, long long calls2,
                      long long calls3, long long Q4, const int tak4[],
                      int prio4, long long lit4, long long calls4) {
    long long sig3 = 0;
    for (int j = 0; j < M; j++) {
        sig(sig3, s[j]);
        sig(sig3, p[j]);
    }
    for (int j = 0; j < M; j++) {
        if (tak3[j] == 1) {
            sig(sig3, j + 1);
        }
    }
    sig(sig3, prio3);
    sig(sig3, lit3);
    sig(sig3, calls1);
    sig(sig3, calls2);
    sig(sig3, calls3);
    sig(sig3, Q4);
    for (int j = 0; j < 4; j++) {
        if (tak4[j] == 1) {
            sig(sig3, j + 1);
        }
    }
    sig(sig3, prio4);
    sig(sig3, lit4);
    sig(sig3, calls4);
    return sig3;
}

//requests, best groups, call counts, signature
void printPart3(int M, const long long s[], const int p[], const int tak3[],
                long long lit3, int prio3, long long calls1, long long calls2,
                long long calls3, bool sameAll, long long Q4, const int tak4[],
                long long lit4, int prio4, long long calls4, long long sig3) {
    cout << "No  Litres  Priority" << endl;
    for (int j = 0; j < M; j++) {
        cout << setw(2) << (j + 1) << "  " << setw(6) << s[j]
             << "  " << setw(8) << p[j] << endl;
    }
    cout << "Best group: requests ";
    printGroup(M, tak3, lit3, prio3);
    cout << endl;
    cout << "Calls: Version 1 = " << calls1
         << ", Version 2 = " << calls2
         << ", Version 3 = " << calls3 << endl;
    cout << "SAME ANSWER IN ALL VERSIONS: ";
    if (sameAll) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }
    cout << "Small test: Q4 = " << Q4 << ", best group ";
    printGroup(4, tak4, lit4, prio4);
    cout << ", " << calls4 << " calls" << endl;
    cout << "P3 SIGNATURE = " << sig3 << endl << endl;
}
//runs part 3 and returns P3 signature 
long long runPart3(int id, bool showOutput) {
    int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
    computeParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);
    long long s[MAX_REQUESTS];
    int p[MAX_REQUESTS];
    createRequests(id, M, s, p);
    long long lit1, lit2, lit3, calls1, calls2, calls3;
    int prio1, prio2, prio3;
    int tak1[MAX_REQUESTS], tak2[MAX_REQUESTS], tak3[MAX_REQUESTS];
    solveTanker(M, Q, s, p, 1, lit1, prio1, tak1, calls1);
    solveTanker(M, Q, s, p, 2, lit2, prio2, tak2, calls2);
    solveTanker(M, Q, s, p, 3, lit3, prio3, tak3, calls3);
    bool sameAll = (lit1 == lit2 && lit2 == lit3 && prio1 == prio2 && prio2 == prio3);
    for (int i = 0; i < M && sameAll; i++) {
        if (tak1[i] != tak2[i] || tak2[i] != tak3[i]) {
            sameAll = false;
        }
    }
    long long Q4 = (s[0] + s[1] + s[2] + s[3]) / 2;
    long long lit4, calls4;
    int prio4, tak4[MAX_REQUESTS];
    solveTanker(4, Q4, s, p, 2, lit4, prio4, tak4, calls4);
    long long sig3 = computeSig3(M, s, p, tak3, prio3, lit3, calls1, calls2,
                                  calls3, Q4, tak4, prio4, lit4, calls4);
    if (showOutput) {
        printPart3(M, s, p, tak3, lit3, prio3, calls1, calls2, calls3,
                   sameAll, Q4, tak4, lit4, prio4, calls4, sig3);
    }
    return sig3;
}

// Part 4

//absolute value of an int
int myAbs(int x) {
    if (x < 0) {
        return -x;
    }
    return x;
}

//each height becomes the average of itself and its 4 neighbours
void smoothOnce(int R, int C, int h[][MAX_COLS]) {
    int nextH[MAX_ROWS][MAX_COLS];
    int dr[4] = {-1, 0, 1, 0};
    int dc[4] = {0, 1, 0, -1};
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            int sum = h[i][j];
            int count = 1;
            for (int d = 0; d < 4; d++) {
                int nr = i + dr[d];
                int nc = j + dc[d];
                if (nr >= 0 && nr < R && nc >= 0 && nc < C) {
                    sum += h[nr][nc];
                    count++;
                }
            }
            nextH[i][j] = sum / count;
        }
    }
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            h[i][j] = nextH[i][j];
        }
    }
}

//marks random free cells as wells or rocks
void placeFeatures(long long &state, int R, int C, int count,
                 const bool blocked[][MAX_COLS], bool mark[][MAX_COLS]) {
    for (int k = 0; k < count; k++) {
        int r, c;
        do {
            r = (int)rnd(state, 0, R - 1);
            c = (int)rnd(state, 0, C - 1);
        } while (blocked[r][c] || mark[r][c]);
        mark[r][c] = true;
    }
}


//meke heights, smooth them and put wells and rocks.
void buildMap(int id, int R, int C, int SM, int KW, int KB,
              int h[][MAX_COLS], bool isWell[][MAX_COLS],
              bool isRock[][MAX_COLS], int rain[][MAX_COLS]) {
    long long state;
    startPart(state, id, 4);
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            h[i][j] = (int)rnd(state, 0, 499);
            isWell[i][j] = false;
            isRock[i][j] = false;
            rain[i][j] = 0;
        }
    }
    for (int round = 0; round < SM; round++) {
        smoothOnce(R, C, h);
    }
    int cr = (int)rnd(state, 0, R - 1);
    int cc = (int)rnd(state, 0, C - 1);
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            h[i][j] += 12 * (myAbs(i - cr) + myAbs(j - cc));
        }
    }
    placeFeatures(state, R, C, KW, isRock, isWell);
    placeFeatures(state, R, C, KB, isWell, isRock);
    int sr = (int)rnd(state, 0, R - 1);
    int sc = (int)rnd(state, 0, C - 1);
    int P = (int)rnd(state, 60, 120);
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (!isRock[i][j]) {
                int val = P - 6 * (myAbs(i - sr) + myAbs(j - sc));
                if (val > 0) {
                    rain[i][j] = val;
                }
            }
        }
    }
}

//order of 4 directions to try
void getDirOrder(int DIR, int dr[4], int dc[4], char sym[4]) {
    int orders[8][4] = {
        {0, 1, 2, 3}, {1, 2, 3, 0}, {2, 3, 0, 1}, {3, 0, 1, 2},
        {0, 3, 2, 1}, {3, 2, 1, 0}, {2, 1, 0, 3}, {1, 0, 3, 2}
    };
    int baseR[4] = {-1, 0, 1, 0};
    int baseC[4] = {0, 1, 0, -1};
    char baseS[4] = {'^', '>', 'v', '<'};
    for (int k = 0; k < 4; k++) {
        int d = orders[DIR][k];
        dr[k] = baseR[d];
        dc[k] = baseC[d];
        sym[k] = baseS[d];
    }
}


//where water goes next
void nextStep(int r, int c, int R, int C, int DIR,
              const int h[][MAX_COLS], const bool isWell[][MAX_COLS],
              const bool isRock[][MAX_COLS], int &nr, int &nc, char &flowCh) {
    if (isRock[r][c]) {
        nr = r;
        nc = c;
        flowCh = '#';
        return;
    }
    if (isWell[r][c]) {
        nr = r;
        nc = c;
        flowCh = 'W';
        return;
    }
    int dr[4], dc[4];
    char sym[4];
    getDirOrder(DIR, dr, dc, sym);
    int bestH = h[r][c];
    nr = r;
    nc = c;
    flowCh = 'o';
    for (int k = 0; k < 4; k++) {
        int tr = r + dr[k];
        int tc = c + dc[k];
        if (tr >= 0 && tr < R && tc >= 0 && tc < C && !isRock[tr][tc]) {
            if (h[tr][tc] < bestH) {
                bestH = h[tr][tc];
                nr = tr;
                nc = tc;
                flowCh = sym[k];
            }
        }
    }
}

//follow water doem to the sink and save answer
void findSink(int r, int c, int R, int C, int DIR,
              const int h[][MAX_COLS], const bool isWell[][MAX_COLS],
              const bool isRock[][MAX_COLS], int memoR[][MAX_COLS],
              int memoC[][MAX_COLS], int &sinkR, int &sinkC, long long &calls) {
    calls++;
    if (memoR[r][c] != -1) {
        sinkR = memoR[r][c];
        sinkC = memoC[r][c];
        return;
    }
    int nr, nc;
    char ch;
    nextStep(r, c, R, C, DIR, h, isWell, isRock, nr, nc, ch);
    if (nr == r && nc == c) {
        memoR[r][c] = r;
        memoC[r][c] = c;
        sinkR = r;
        sinkC = c;
        return;
    }
    findSink(nr, nc, R, C, DIR, h, isWell, isRock, memoR, memoC, sinkR, sinkC, calls);
    memoR[r][c] = sinkR;
    memoC[r][c] = sinkC;
}

//no answer save
void findSinkNoMem(int r, int c, int R, int C, int DIR,
                   const int h[][MAX_COLS], const bool isWell[][MAX_COLS],
                   const bool isRock[][MAX_COLS], int &sinkR, int &sinkC, long long &calls) {
    calls++;
    int nr, nc;
    char ch;
    nextStep(r, c, R, C, DIR, h, isWell, isRock, nr, nc, ch);
    if (nr == r && nc == c) {
        sinkR = r;
        sinkC = c;
        return;
    }
    findSinkNoMem(nr, nc, R, C, DIR, h, isWell, isRock, sinkR, sinkC, calls);
}

//change basin number into letter or digit
char basinLetter(int idx) {
    if (idx < 26) {
        return char('A' + idx);
    }
    if (idx < 52) {
        return char('a' + (idx - 26));
    }
    return char('0' + (idx - 52) % 10);
}

//find sink of every cell and make basins
void traceCells(int R, int C, int DIR, const int h[][MAX_COLS],
                const bool isWell[][MAX_COLS], const bool isRock[][MAX_COLS],
                int cellSinkR[][MAX_COLS], int cellSinkC[][MAX_COLS],
                int sinkRList[], int sinkCList[], int &numBasins,
                long long &callsMem, long long &callsNoMem) {
    int memoR[MAX_ROWS][MAX_COLS], memoC[MAX_ROWS][MAX_COLS];
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            memoR[i][j] = -1;
            memoC[i][j] = -1;
        }
    }
    callsMem = 0;
    callsNoMem = 0;
    numBasins = 0;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (!isRock[i][j]) {
                int sr, sc, sr2, sc2;
                findSink(i, j, R, C, DIR, h, isWell, isRock, memoR, memoC, sr, sc, callsMem);
                findSinkNoMem(i, j, R, C, DIR, h, isWell, isRock, sr2, sc2, callsNoMem);
                cellSinkR[i][j] = sr;
                cellSinkC[i][j] = sc;
                bool exists = false;
                for (int b = 0; b < numBasins; b++) {
                    if (sinkRList[b] == sr && sinkCList[b] == sc) {
                        exists = true;
                        break;
                    }
                }
                if (!exists) {
                    sinkRList[numBasins] = sr;
                    sinkCList[numBasins] = sc;
                    numBasins++;
                }
            }
        }
    }
}

//sorts sinks by height, then row, then column
void sortSinks(const int h[][MAX_COLS], int sinkRList[], int sinkCList[], int numBasins) {
    for (int i = 0; i < numBasins - 1; i++) {
        int best = i;
        for (int j = i + 1; j < numBasins; j++) {
            int rA = sinkRList[j], cA = sinkCList[j];
            int rB = sinkRList[best], cB = sinkCList[best];
            if (h[rA][cA] < h[rB][cB] ||
               (h[rA][cA] == h[rB][cB] && rA < rB) ||
               (h[rA][cA] == h[rB][cB] && rA == rB && cA < cB)) {
                best = j;
            }
        }
        int tr = sinkRList[i];
        sinkRList[i] = sinkRList[best];
        sinkRList[best] = tr;
        int tc = sinkCList[i];
        sinkCList[i] = sinkCList[best];
        sinkCList[best] = tc;
    }
}

//builds basin map, cells and rainwater per basin
void fillBasins(int R, int C, const bool isRock[][MAX_COLS], const int rain[][MAX_COLS],
                const int cellSinkR[][MAX_COLS], const int cellSinkC[][MAX_COLS],
                const int sinkRList[], const int sinkCList[], int numBasins,
                char basinMap[][MAX_COLS], int basinIndex[][MAX_COLS],
                int basinCells[], long long basinWater[]) {
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            basinMap[i][j] = '#';
            basinIndex[i][j] = -1;
        }
    }
    for (int b = 0; b < numBasins; b++) {
        basinCells[b] = 0;
        basinWater[b] = 0;
        char letter = basinLetter(b);
        for (int i = 0; i < R; i++) {
            for (int j = 0; j < C; j++) {
                if (!isRock[i][j] &&
                    cellSinkR[i][j] == sinkRList[b] &&
                    cellSinkC[i][j] == sinkCList[b]) {
                    basinMap[i][j] = letter;
                    basinIndex[i][j] = b;
                    basinCells[b]++;
                    basinWater[b] += (long long)rain[i][j] * 200;
                }
            }
        }
    }
}

//runs the whole basin analysis
void analyzeBasins(int R, int C, int DIR, const int h[][MAX_COLS],
                   const bool isWell[][MAX_COLS], const bool isRock[][MAX_COLS],
                   const int rain[][MAX_COLS], char flowMap[][MAX_COLS],
                   char basinMap[][MAX_COLS], int basinIndex[][MAX_COLS],
                   int sinkRList[], int sinkCList[], int basinCells[],
                   long long basinWater[], int &numBasins,
                   long long &callsMem, long long &callsNoMem) {
    int cellSinkR[MAX_ROWS][MAX_COLS], cellSinkC[MAX_ROWS][MAX_COLS];
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            int nr, nc;
            nextStep(i, j, R, C, DIR, h, isWell, isRock, nr, nc, flowMap[i][j]);
        }
    }
    traceCells(R, C, DIR, h, isWell, isRock, cellSinkR, cellSinkC,
               sinkRList, sinkCList, numBasins, callsMem, callsNoMem);
    sortSinks(h, sinkRList, sinkCList, numBasins);
    fillBasins(R, C, isRock, rain, cellSinkR, cellSinkC, sinkRList, sinkCList,
               numBasins, basinMap, basinIndex, basinCells, basinWater);
}

//prints height, flow and basin maps
void printGridMaps(int R, int C, const int h[][MAX_COLS],
                   const char flowMap[][MAX_COLS], const char basinMap[][MAX_COLS],
                   bool showHeights) {
    if (showHeights) {
        cout << "Height map:" << endl;
        for (int i = 0; i < R; i++) {
            for (int j = 0; j < C; j++) {
                cout << setw(4) << h[i][j];
            }
            cout << endl;
        }
    }
    cout << "Flow map:" << endl;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            cout << flowMap[i][j];
        }
        cout << endl;
    }
    cout << "Basin map:" << endl;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            cout << basinMap[i][j];
        }
        cout << endl;
    }
}

//prints the basin table and call counts
void printBasinTable(const int h[][MAX_COLS], const bool isWell[][MAX_COLS],
                     const int sinkRList[], const int sinkCList[],
                     const int basinCells[], const long long basinWater[],
                     int numBasins, long long callsMem, long long callsNoMem) {
    cout << "Basin  Sink       Height  Type     Cells       Water" << endl;
    for (int b = 0; b < numBasins; b++) {
        int sr = sinkRList[b], sc = sinkCList[b];
        cout << "  " << basinLetter(b) << "    (" << setw(2) << sr << "," << setw(2) << sc << ")"
             << "  " << setw(6) << h[sr][sc] << "  ";
        if (isWell[sr][sc]) {
            cout << "WELL   ";
        } else {
            cout << "NATURAL";
        }
        cout << "  " << setw(5) << basinCells[b]
             << "  " << setw(10) << basinWater[b] << endl;
    }
    cout << "Calls: " << callsMem << " with memory, " << callsNoMem << " without" << endl;
}

//compute signature P4
long long computeSig4(int R, int C, const int h[][MAX_COLS],
                      const char basinMap[][MAX_COLS], const int sinkRList[],
                      const int sinkCList[], const int basinCells[],
                      const long long basinWater[], int numBasins,
                      long long callsMem, long long callsNoMem) {
    long long sig4 = 0;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            sig(sig4, h[i][j]);
        }
    }
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            sig(sig4, (long long)basinMap[i][j]);
        }
    }
    for (int b = 0; b < numBasins; b++) {
        sig(sig4, sinkRList[b]);
        sig(sig4, sinkCList[b]);
        sig(sig4, basinCells[b]);
        sig(sig4, basinWater[b]);
    }
    sig(sig4, callsMem);
    sig(sig4, callsNoMem);
    return sig4;
}

//runs part 4 and returns P4 signature
long long runPart4(int id, bool showOutput) {
    int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
    computeParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);
    int h[MAX_ROWS][MAX_COLS], rain[MAX_ROWS][MAX_COLS];
    bool isWell[MAX_ROWS][MAX_COLS], isRock[MAX_ROWS][MAX_COLS];
    buildMap(id, R, C, SM, KW, KB, h, isWell, isRock, rain);
    char flowMap[MAX_ROWS][MAX_COLS], basinMap[MAX_ROWS][MAX_COLS];
    int basinIndex[MAX_ROWS][MAX_COLS];
    int sinkRList[MAX_BASINS], sinkCList[MAX_BASINS], basinCells[MAX_BASINS];
    long long basinWater[MAX_BASINS];
    int numBasins = 0;
    long long callsMem = 0, callsNoMem = 0;
    analyzeBasins(R, C, DIR, h, isWell, isRock, rain, flowMap, basinMap,
                  basinIndex, sinkRList, sinkCList, basinCells, basinWater,
                  numBasins, callsMem, callsNoMem);
    long long sig4 = computeSig4(R, C, h, basinMap, sinkRList, sinkCList,
                                  basinCells, basinWater, numBasins, callsMem, callsNoMem);
    if (showOutput) {
        printGridMaps(R, C, h, flowMap, basinMap, true);
        printBasinTable(h, isWell, sinkRList, sinkCList, basinCells,
                        basinWater, numBasins, callsMem, callsNoMem);
        cout << "P4 SIGNATURE = " << sig4 << endl << endl;
    }
    return sig4;
}

// Part 5

//random pipe network as a matrix and a pipe list
void buildNetwork(int id, int NR, long long A[][MAX_RES],
                  int pipeU[], int pipeV[], int &numPipes) {
    long long state;
    startPart(state, id, 5);
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) {
            A[i][j] = 0;
        }
    }
    for (int u = 0; u < NR; u++) {
        for (int v = u + 1; v < NR; v++) {
            if (rnd(state, 1, 100) <= 40) {
                A[u][v] = 1;
                A[v][u] = 1;
            }
        }
    }
    for (int v = 1; v < NR; v++) {
        bool hasPrev = false;
        for (int u = 0; u < v; u++) {
            if (A[u][v] == 1) {
                hasPrev = true;
                break;
            }
        }
        if (!hasPrev) {
            A[v - 1][v] = 1;
            A[v][v - 1] = 1;
        }
    }
    numPipes = 0;
    for (int u = 0; u < NR; u++) {
        for (int v = u + 1; v < NR; v++) {
            if (A[u][v] == 1) {
                pipeU[numPipes] = u;
                pipeV[numPipes] = v;
                numPipes++;
            }
        }
    }
}


//
void multiplyMatrix(int NR, const long long X[][MAX_RES],
                    const long long Y[][MAX_RES], long long Z[][MAX_RES]) {
    long long tmp[MAX_RES][MAX_RES];
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) {
            long long sum = 0;
            for (int k = 0; k < NR; k++) {
                long long prod = (X[i][k] * Y[k][j]) % WALK_MOD;
                sum = (sum + prod) % WALK_MOD;
            }
            tmp[i][j] = sum;
        }
    }
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) {
            Z[i][j] = tmp[i][j];
        }
    }
}

//finds A^k by multiplying again and again
void powerRepeated(int NR, const long long A[][MAX_RES], int k,
                   long long W[][MAX_RES], long long &mults) {
    mults = 0;
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) {
            W[i][j] = A[i][j];
        }
    }
    for (int step = 1; step < k; step++) {
        multiplyMatrix(NR, W, A, W);
        mults++;
    }
}

//finds A^k by making k half
void powerRecursive(int NR, const long long A[][MAX_RES], int k,
                    long long P[][MAX_RES], long long &mults) {
    if (k == 1) {
        for (int i = 0; i < NR; i++) {
            for (int j = 0; j < NR; j++) {
                P[i][j] = A[i][j];
            }
        }
        return;
    }
    long long H[MAX_RES][MAX_RES];
    powerRecursive(NR, A, k / 2, H, mults);
    multiplyMatrix(NR, H, H, P);
    mults++;
    if (k % 2 == 1) {
        multiplyMatrix(NR, P, A, P);
        mults++;
    }
}


//find determinant using recursion
long long det(long long m[][MAX_RES], int s, long long &calls) {
    calls++;
    if (s == 1) {
        return m[0][0];
    }
    long long total = 0;
    for (int col = 0; col < s; col++) {
        long long sub[MAX_RES][MAX_RES];
        for (int r = 1; r < s; r++) {
            int subCol = 0;
            for (int c = 0; c < s; c++) {
                if (c != col) {
                    sub[r - 1][subCol] = m[r][c];
                    subCol++;
                }
            }
        }
        long long d = det(sub, s - 1, calls);
        if (col % 2 == 0) {
            total += m[0][col] * d;
        } else {
            total -= m[0][col] * d;
        }
    }
    return total;
}

//counts pipe plans using the determinant of the Laplacian
long long countPlansDet(int NR, const long long A[][MAX_RES], long long &detCalls) {
    detCalls = 0;
    if (NR <= 1) {
        return 1;
    }
    long long L[MAX_RES][MAX_RES];
    for (int i = 0; i < NR; i++) {
        long long deg = 0;
        for (int j = 0; j < NR; j++) {
            if (A[i][j] == 1) {
                deg++;
                L[i][j] = -1;
            } else {
                L[i][j] = 0;
            }
        }
        L[i][i] = deg;
    }
    return det(L, NR - 1, detCalls);
}

//mark every reservoir we can reach with chosen pipes
void visitReservoir(int u, int NR, const int chosen[], const int pipeU[],
                    const int pipeV[], bool visited[]) {
    visited[u] = true;
    for (int k = 0; k < NR - 1; k++) {
        int pIdx = chosen[k];
        int a = pipeU[pIdx];
        int b = pipeV[pIdx];
        if (a == u && !visited[b]) {
            visitReservoir(b, NR, chosen, pipeU, pipeV, visited);
        } else if (b == u && !visited[a]) {
            visitReservoir(a, NR, chosen, pipeU, pipeV, visited);
        }
    }
}

//try every group pf pipes and count the good ones
void searchGroups(int startIdx, int count, int NR, int numPipes,
                  const int pipeU[], const int pipeV[], int chosen[],
                  long long &groupsChecked, long long &plansFound) {
    if (count == NR - 1) {
        groupsChecked++;
        bool visited[MAX_RES];
        for (int i = 0; i < NR; i++) {
            visited[i] = false;
        }
        visitReservoir(0, NR, chosen, pipeU, pipeV, visited);
        bool allReachable = true;
        for (int i = 0; i < NR; i++) {
            if (!visited[i]) {
                allReachable = false;
                break;
            }
        }
        if (allReachable) {
            plansFound++;
        }
        return;
    }
    for (int i = startIdx; i < numPipes; i++) {
        chosen[count] = i;
        searchGroups(i + 1, count + 1, NR, numPipes,
                     pipeU, pipeV, chosen, groupsChecked, plansFound);
    }
}

//make part 5 signature
long long computeSig5(int NR, int numPipes, const int pipeU[], const int pipeV[],
                      const long long W[][MAX_RES], long long mult1, long long mult2,
                      long long plans1, long long detCalls,
                      long long groupsChecked, long long plans2) {
    long long sig5 = 0;
    sig(sig5, NR);
    sig(sig5, numPipes);
    for (int p = 0; p < numPipes; p++) {
        sig(sig5, pipeU[p]);
        sig(sig5, pipeV[p]);
    }
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) {
            sig(sig5, W[i][j]);
        }
    }
    sig(sig5, mult1);
    sig(sig5, mult2);
    sig(sig5, plans1);
    sig(sig5, detCalls);
    sig(sig5, groupsChecked);
    sig(sig5, plans2);
    return sig5;
}

//print part 5 results
void printPart5(int NR, int K, int numPipes, const int pipeU[], const int pipeV[],
                const long long A[][MAX_RES], const long long A2[][MAX_RES],
                const long long W[][MAX_RES], long long mult1, long long mult2,
                long long plans1, long long detCalls, long long plans2,
                long long groupsChecked, long long sig5) {
    cout << "Pipes (" << numPipes << "):";
    for (int p = 0; p < numPipes; p++) {
        cout << " " << char('A' + pipeU[p]) << char('A' + pipeV[p]);
    }
    cout << endl << "Matrix A:" << endl;
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) {
            cout << setw(2) << A[i][j];
        }
        cout << endl;
    }
    cout << "Diagonal of A^2:";
    for (int i = 0; i < NR; i++) {
        cout << " " << A2[i][i];
    }
    cout << endl << "Matrix W = A^" << K << ":" << endl;
    for (int i = 0; i < NR; i++) {
        for (int j = 0; j < NR; j++) {
            cout << setw(8) << W[i][j];
        }
        cout << endl;
    }
    cout << "Multiplications: " << mult1 << " (Method 1) and " << mult2 << " (Method 2)" << endl;
    cout << "Plans: " << plans1 << " (Method 1, det calls " << detCalls
         << ") and " << plans2 << " (Method 2, groups checked " << groupsChecked << ")" << endl;
    cout << "P5 SIGNATURE = " << sig5 << endl << endl;
}

//run part 5 and return singnature P5
long long runPart5(int id, bool showOutput) {
    int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
    computeParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);
    long long A[MAX_RES][MAX_RES], A2[MAX_RES][MAX_RES];
    int pipeU[MAX_PIPES], pipeV[MAX_PIPES], numPipes = 0;
    buildNetwork(id, NR, A, pipeU, pipeV, numPipes);
    multiplyMatrix(NR, A, A, A2);
    long long W1[MAX_RES][MAX_RES], W2[MAX_RES][MAX_RES];
    long long mult1 = 0, mult2 = 0;
    powerRepeated(NR, A, K, W1, mult1);
    powerRecursive(NR, A, K, W2, mult2);
    long long detCalls = 0, groupsChecked = 0, plans2 = 0;
    long long plans1 = countPlansDet(NR, A, detCalls);
    int chosen[MAX_RES];
    searchGroups(0, 0, NR, numPipes, pipeU, pipeV, chosen, groupsChecked, plans2);
    long long sig5 = computeSig5(NR, numPipes, pipeU, pipeV, W1, mult1, mult2,
                                  plans1, detCalls, groupsChecked, plans2);
    if (showOutput) {
        printPart5(NR, K, numPipes, pipeU, pipeV, A, A2, W1, mult1, mult2,
                   plans1, detCalls, plans2, groupsChecked, sig5);
    }
    return sig5;
}

// Part 6


void appendChar(char buf[], int &pos, char ch) {
    buf[pos] = ch;
    pos++;
    buf[pos] = '\0';
}

void appendNumber(char buf[], int &pos, int val) {
    char digits[20];
    int dCount = 0;
    if (val == 0) {
        appendChar(buf, pos, '0');
        return;
    }
    while (val > 0) {
        digits[dCount++] = char('0' + (val % 10));
        val /= 10;
    }
    for (int i = dCount - 1; i >= 0; i--) {
        appendChar(buf, pos, digits[i]);
    }
}

//make SMS report text
void buildReport(int id, int R, int C, const char basinMap[][MAX_COLS],
                 char report[], int &reportLen) {
    int pos = 0;
    report[0] = '\0';
    const char prefix[6] = {'K', 'A', 'R', 'E', 'Z', '\0'};
    for (int i = 0; prefix[i] != '\0'; i++) {
        appendChar(report, pos, prefix[i]);
    }
    int div = 100000;
    for (int d = 0; d < 6; d++) {
        appendChar(report, pos, char('0' + (id / div) % 10));
        div /= 10;
    }
    appendChar(report, pos, ':');
    for (int i = 0; i < R; i++) {
        if (i > 0) {
            appendChar(report, pos, '/');
        }
        int j = 0;
        while (j < C) {
            char ch = basinMap[i][j];
            int count = 1;
            while (j + count < C && basinMap[i][j + count] == ch) {
                count++;
            }
            if (count > 1) {
                appendNumber(report, pos, count);
            }
            appendChar(report, pos, ch);
            j += count;
        }
    }
    reportLen = pos;
}

//make a hash number from the report 
long long reportHash(const char report[]) {
    long long h = 0;
    for (int i = 0; report[i] != '\0'; i++) {
        h = (h * 131 + (long long)(unsigned char)report[i]) % HASH_MOD;
    }
    return h;
}

bool decodeRow(const char report[], int &pos, int C, char rowOut[]) {
    int c = 0;
    while (report[pos] != '\0' && report[pos] != '/') {
        int count = 0;
        while (report[pos] >= '0' && report[pos] <= '9') {
            count = count * 10 + (report[pos] - '0');
            pos++;
        }
        if (count == 0) {
            count = 1;
        }
        if (report[pos] == '\0' || report[pos] == '/') {
            return false;
        }
        char ch = report[pos++];
        for (int k = 0; k < count; k++) {
            if (c >= C) {
                return false;
            }
            rowOut[c++] = ch;
        }
    }
    return c == C;
}

//decodes the report and checks it matches the map
bool checkRoundTrip(const char report[], int R, int C,
                    const char basinMap[][MAX_COLS]) {
    int pos = 0;
    while (report[pos] != '\0' && report[pos] != ':') {
        pos++;
    }
    if (report[pos] != ':') {
        return false;
    }
    pos++;
    char rowOut[MAX_COLS];
    for (int r = 0; r < R; r++) {
        if (r > 0) {
            if (report[pos] != '/') {
                return false;
            }
            pos++;
        }
        if (!decodeRow(report, pos, C, rowOut)) {
            return false;
        }
        for (int c = 0; c < C; c++) {
            if (rowOut[c] != basinMap[r][c]) {
                return false;
            }
        }
    }
    return report[pos] == '\0';
}

long long computeSig2Quiet(int N, int PCT, int VAR, const int typeNum[],
                           const long long demand[], long long totalDemand) {
    long long V = computeV(totalDemand, PCT);
    int orderA[MAX_MOHALLAS];
    buildOrderA(N, VAR, typeNum, demand, orderA);
    long long shareA[MAX_MOHALLAS], shareB[MAX_MOHALLAS];
    DistributeWaterA(N, V, demand, orderA, shareA);
    DistributeWaterB(N, V, demand, totalDemand, shareB);
    int fullA, zeroA, fullB, zeroB;
    long long minA, avgA, minB, avgB;
    computeMeasures(N, demand, shareA, fullA, zeroA, minA, avgA);
    computeMeasures(N, demand, shareB, fullB, zeroB, minB, avgB);
    long long sig2 = 0;
    sig(sig2, V);
    for (int i = 0; i < N; i++) {
        sig(sig2, shareA[i]);
    }
    for (int i = 0; i < N; i++) {
        sig(sig2, shareB[i]);
    }
    sig(sig2, fullA);
    sig(sig2, zeroA);
    sig(sig2, minA);
    sig(sig2, avgA);
    sig(sig2, fullB);
    sig(sig2, zeroB);
    sig(sig2, minB);
    sig(sig2, avgB);
    long long sorted[MAX_MOHALLAS];
    sortDemands(N, demand, sorted);
    long long X[3] = {V / N, 50000, 250000};
    for (int q = 0; q < 3; q++) {
        int binComps, linComps;
        int binAns = binaryCount(N, sorted, X[q], binComps);
        linearCount(N, sorted, X[q], linComps);
        sig(sig2, X[q]);
        sig(sig2, binAns);
        sig(sig2, binComps);
        sig(sig2, linComps);
    }
    return sig2;
}

void getEarlySigs(int id, long long &sig0, long long &sig1, long long &sig2) {
    int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
    computeParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);
    sig0 = 0;
    sig(sig0, N);
    sig(sig0, PCT);
    sig(sig0, VAR);
    sig(sig0, M);
    sig(sig0, Q);
    sig(sig0, R);
    sig(sig0, C);
    sig(sig0, SM);
    sig(sig0, DIR);
    sig(sig0, KW);
    sig(sig0, KB);
    sig(sig0, NR);
    sig(sig0, K);
    char type[MAX_MOHALLAS], codes[MAX_MOHALLAS][CODE_LEN];
    int typeNum[MAX_MOHALLAS], size[MAX_MOHALLAS], LR[MAX_MOHALLAS], LC[MAX_MOHALLAS];
    long long demand[MAX_MOHALLAS], totalDemand = 0;
    createMohallas(id, N, type, typeNum, size, codes, LR, LC, demand, totalDemand, sig1);
    sig2 = computeSig2Quiet(N, PCT, VAR, typeNum, demand, totalDemand);
}

void assignBasins(int N, int R, int C, const int LR[], const int LC[],
                  const bool isRock[][MAX_COLS], const char basinMap[][MAX_COLS],
                  const int basinIndex[][MAX_COLS], char mohallaBasin[],
                  int mohallaBIdx[], int &cutOffCount) {
    cutOffCount = 0;
    for (int i = 0; i < N; i++) {
        int mr = LR[i] * R / 100;
        int mc = LC[i] * C / 100;
        if (isRock[mr][mc]) {
            mohallaBasin[i] = '#';
            mohallaBIdx[i] = -1;
            cutOffCount++;
        } else {
            mohallaBasin[i] = basinMap[mr][mc];
            mohallaBIdx[i] = basinIndex[mr][mc];
        }
    }
}

void supplyBasin(int N, int R, int C, const int LR[], const int LC[],
                 const long long demand[], const bool isRock[][MAX_COLS],
                 const char basinMap[][MAX_COLS], const int basinIndex[][MAX_COLS],
                 int numBasins, const long long basinWater[],
                 char mohallaBasin[], long long received[],
                 long long &delivered, int &cutOffCount, long long &waterLeft) {
    int mohallaBIdx[MAX_MOHALLAS];
    assignBasins(N, R, C, LR, LC, isRock, basinMap, basinIndex,
                 mohallaBasin, mohallaBIdx, cutOffCount);
    for (int i = 0; i < N; i++) {
        received[i] = 0;
    }
    waterLeft = 0;
    for (int b = 0; b < numBasins; b++) {
        int members[MAX_MOHALLAS];
        long long subDemand[MAX_MOHALLAS];
        int mCount = 0;
        long long bDemand = 0;
        for (int i = 0; i < N; i++) {
            if (mohallaBIdx[i] == b) {
                members[mCount] = i;
                subDemand[mCount] = demand[i];
                bDemand += demand[i];
                mCount++;
            }
        }
        if (mCount == 0) {
            waterLeft += basinWater[b];
        } else if (bDemand <= basinWater[b]) {
            for (int k = 0; k < mCount; k++) {
                received[members[k]] = subDemand[k];
            }
            waterLeft += (basinWater[b] - bDemand);
        } else {
            long long subShare[MAX_MOHALLAS];
            DistributeWaterB(mCount, basinWater[b], subDemand, bDemand, subShare);
            for (int k = 0; k < mCount; k++) {
                received[members[k]] = subShare[k];
            }
        }
    }
    delivered = 0;
    for (int i = 0; i < N; i++) {
        delivered += received[i];
    }
}

//makes the Part 6 signature
long long computeSig6(int N, int reportLen, int smsNeeded, long long repHash,
                      const char mohallaBasin[], const long long received[],
                      long long delivered, long long waterLeft) {
    long long sig6 = 0;
    sig(sig6, reportLen);
    sig(sig6, smsNeeded);
    sig(sig6, repHash);
    for (int i = 0; i < N; i++) {
        sig(sig6, (long long)mohallaBasin[i]);
        sig(sig6, received[i]);
    }
    sig(sig6, delivered);
    sig(sig6, waterLeft);
    return sig6;
}

//prints the Part 6 results
void printPart6(int N, const char codes[][CODE_LEN], const char report[], int reportLen,
                int smsNeeded, long long repHash, bool roundTripOk,
                const char mohallaBasin[], const long long demand[],
                const long long received[], long long delivered,
                int cutOffCount, long long waterLeft,
                long long sig6, long long finalSig) {
    cout << "SMS Report: " << report << endl;
    cout << "Length " << reportLen << ", SMS needed " << smsNeeded
         << ", hash " << repHash << endl;
    cout << "ROUND TRIP: ";
    if (roundTripOk) {
        cout << "OK" << endl;
    } else {
        cout << "FAILED" << endl;
    }
    cout << "No  Code    Basin      Demand    Received  Percent" << endl;
    for (int i = 0; i < N; i++) {
        long long pct = received[i] * 100 / demand[i];
        cout << setw(2) << (i + 1) << "  " << codes[i] << "    "
             << mohallaBasin[i] << "    " << setw(10) << demand[i]
             << "  " << setw(10) << received[i]
             << "  " << setw(6) << pct << "%" << endl;
    }
    cout << "Delivered " << delivered << " litres, cut off " << cutOffCount
         << ", water left " << waterLeft << " litres." << endl;
    cout << "P6 SIGNATURE = " << sig6 << endl;
    cout << "FINAL = " << finalSig << endl << endl;
}

//run part 6 and return P6 signature
void runPart6(int id, bool showOutput, long long &sig6, long long &finalSig) {
    int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
    computeParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);
    char type[MAX_MOHALLAS], codes[MAX_MOHALLAS][CODE_LEN];
    int typeNum[MAX_MOHALLAS], size[MAX_MOHALLAS], LR[MAX_MOHALLAS], LC[MAX_MOHALLAS];
    long long demand[MAX_MOHALLAS], totalDemand = 0, sig1 = 0;
    createMohallas(id, N, type, typeNum, size, codes, LR, LC, demand, totalDemand, sig1);
    int h[MAX_ROWS][MAX_COLS], rain[MAX_ROWS][MAX_COLS];
    bool isWell[MAX_ROWS][MAX_COLS], isRock[MAX_ROWS][MAX_COLS];
    buildMap(id, R, C, SM, KW, KB, h, isWell, isRock, rain);
    char flowMap[MAX_ROWS][MAX_COLS], basinMap[MAX_ROWS][MAX_COLS];
    int basinIndex[MAX_ROWS][MAX_COLS], sinkRList[MAX_BASINS], sinkCList[MAX_BASINS], basinCells[MAX_BASINS];
    long long basinWater[MAX_BASINS], callsMem = 0, callsNoMem = 0;
    int numBasins = 0;
    analyzeBasins(R, C, DIR, h, isWell, isRock, rain, flowMap, basinMap,
                  basinIndex, sinkRList, sinkCList, basinCells, basinWater,
                  numBasins, callsMem, callsNoMem);
    char report[MAX_REPORT];
    int reportLen = 0;
    buildReport(id, R, C, basinMap, report, reportLen);
    int smsNeeded = (reportLen + SMS_LEN - 1) / SMS_LEN;
    long long repHash = reportHash(report);
    bool roundTripOk = checkRoundTrip(report, R, C, basinMap);
    char mohallaBasin[MAX_MOHALLAS];
    long long received[MAX_MOHALLAS], delivered = 0, waterLeft = 0;
    int cutOffCount = 0;
    supplyBasin(N, R, C, LR, LC, demand, isRock, basinMap, basinIndex,
                numBasins, basinWater, mohallaBasin, received,
                delivered, cutOffCount, waterLeft);
    sig6 = computeSig6(N, reportLen, smsNeeded, repHash, mohallaBasin, received, delivered, waterLeft);
    long long sig0, s1, sig2;
    getEarlySigs(id, sig0, s1, sig2);
    finalSig = 0;
    sig(finalSig, sig0);
    sig(finalSig, s1);
    sig(finalSig, sig2);
    sig(finalSig, runPart3(id, false));
    sig(finalSig, runPart4(id, false));
    sig(finalSig, runPart5(id, false));
    sig(finalSig, sig6);
    if (showOutput) {
        printPart6(N, codes, report, reportLen, smsNeeded, repHash, roundTripOk,
                   mohallaBasin, demand, received, delivered, cutOffCount, waterLeft, sig6, finalSig);
    }
}

int textLength(const char s[]) {
    int len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

void copyText(char dst[], const char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

void toUpperText(char s[]) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = char(s[i] - 32);
        }
    }
}

int compareText(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return a[i] - b[i];
        }
        i++;
    }
    return a[i] - b[i];
}

int splitWords(const char line[], char words[][MAX_LINE], int maxWords) {
    int count = 0;
    int i = 0;
    while (line[i] != '\0') {
        while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r') {
            i++;
        }
        if (line[i] == '\0') {
            break;
        }
        if (count < maxWords) {
            int j = 0;
            while (line[i] != '\0' && line[i] != ' ' &&
                   line[i] != '\t' && line[i] != '\r') {
                words[count][j++] = line[i++];
            }
            words[count][j] = '\0';
            count++;
        } else {
            break;
        }
    }
    return count;
}

long long parseNumber(const char s[], bool &ok) {
    int len = textLength(s);
    if (len == 0 || len > 9) {
        ok = false;
        return 0;
    }
    long long val = 0;
    for (int i = 0; i < len; i++) {
        if (s[i] < '0' || s[i] > '9') {
            ok = false;
            return 0;
        }
        val = val * 10 + (s[i] - '0');
    }
    ok = true;
    return val;
}

int getCommandCode(const char cmd[]) {
    if (sameText(cmd, "ID")) { return 1; }
    if (sameText(cmd, "PARAMS")) { return 2; }
    if (sameText(cmd, "PEOPLE")) { return 3; }
    if (sameText(cmd, "SHARE")) { return 4; }
    if (sameText(cmd, "TANKER")) { return 5; }
    if (sameText(cmd, "MAP")) { return 6; }
    if (sameText(cmd, "PIPES")) { return 7; }
    if (sameText(cmd, "REPORT")) { return 8; }
    if (sameText(cmd, "FIND")) { return 9; }
    if (sameText(cmd, "TESTMAP")) { return 10; }
    if (sameText(cmd, "TESTPIPES")) { return 11; }
    if (sameText(cmd, "ALL")) { return 12; }
    if (sameText(cmd, "SIGN")) { return 13; }
    if (sameText(cmd, "HELP")) { return 14; }
    if (sameText(cmd, "QUIT")) { return 15; }
    return 0;
}

void sortCodes(int N, const char codes[][CODE_LEN], int sortedIdx[]) {
    for (int i = 0; i < N; i++) {
        sortedIdx[i] = i;
    }
    for (int i = 0; i < N - 1; i++) {
        int best = i;
        for (int j = i + 1; j < N; j++) {
            if (compareText(codes[sortedIdx[j]], codes[sortedIdx[best]]) < 0) {
                best = j;
            }
        }
        int tmp = sortedIdx[i];
        sortedIdx[i] = sortedIdx[best];
        sortedIdx[best] = tmp;
    }
}

void runFind(int id, const char targetCode[]) {
    int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
    computeParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);
    char type[MAX_MOHALLAS], codes[MAX_MOHALLAS][CODE_LEN];
    int typeNum[MAX_MOHALLAS], size[MAX_MOHALLAS], LR[MAX_MOHALLAS], LC[MAX_MOHALLAS];
    long long demand[MAX_MOHALLAS], totalDemand = 0, sig1 = 0;
    createMohallas(id, N, type, typeNum, size, codes, LR, LC, demand, totalDemand, sig1);
    int sortedIdx[MAX_MOHALLAS];
    sortCodes(N, codes, sortedIdx);
    int lo = 0, hi = N - 1, comparisons = 0, foundIdx = -1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        comparisons++;
        int cmp = compareText(codes[sortedIdx[mid]], targetCode);
        if (cmp == 0) {
            foundIdx = sortedIdx[mid];
            break;
        } else if (cmp < 0) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    if (foundIdx != -1) {
        cout << "FIND " << targetCode << ": mohalla " << (foundIdx + 1)
             << " (type " << type[foundIdx] << ", size " << size[foundIdx]
             << ", demand " << demand[foundIdx] << ", location ("
             << LR[foundIdx] << ", " << LC[foundIdx] << ")) found in "
             << comparisons << " comparisons." << endl;
    } else {
        cout << "FIND " << targetCode << ": not found ("
             << comparisons << " comparisons)." << endl;
    }
}

void flushLine() {
    char rest[MAX_LINE];
    cin.getline(rest, MAX_LINE);
}

void runTestMap(int id, int r, int c) {
    int N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K;
    computeParams(id, N, PCT, VAR, M, Q, R, C, SM, DIR, KW, KB, NR, K);
    int h[MAX_ROWS][MAX_COLS], rain[MAX_ROWS][MAX_COLS];
    bool isWell[MAX_ROWS][MAX_COLS], isRock[MAX_ROWS][MAX_COLS];
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            cin >> h[i][j];
            isWell[i][j] = false;
            isRock[i][j] = false;
            rain[i][j] = 0;
        }
    }
    flushLine();
    char flowMap[MAX_ROWS][MAX_COLS], basinMap[MAX_ROWS][MAX_COLS];
    int basinIndex[MAX_ROWS][MAX_COLS], sinkRList[MAX_BASINS], sinkCList[MAX_BASINS], basinCells[MAX_BASINS];
    long long basinWater[MAX_BASINS], callsMem = 0, callsNoMem = 0;
    int numBasins = 0;
    analyzeBasins(r, c, DIR, h, isWell, isRock, rain, flowMap, basinMap,
                  basinIndex, sinkRList, sinkCList, basinCells, basinWater,
                  numBasins, callsMem, callsNoMem);
    printGridMaps(r, c, h, flowMap, basinMap, false);
    printBasinTable(h, isWell, sinkRList, sinkCList, basinCells,
                    basinWater, numBasins, callsMem, callsNoMem);
    cout << endl;
}

void runTestPipes(int n, int m) {
    long long A[MAX_RES][MAX_RES];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            A[i][j] = 0;
        }
    }
    for (int k = 0; k < m; k++) {
        char ch1, ch2;
        cin >> ch1 >> ch2;
        if (ch1 >= 'a' && ch1 <= 'z') {
            ch1 = char(ch1 - 32);
        }
        if (ch2 >= 'a' && ch2 <= 'z') {
            ch2 = char(ch2 - 32);
        }
        int u = ch1 - 'A';
        int v = ch2 - 'A';
        if (u >= 0 && u < n && v >= 0 && v < n && u != v) {
            A[u][v] = 1;
            A[v][u] = 1;
        }
    }
    flushLine();
    int pipeU[MAX_PIPES], pipeV[MAX_PIPES], numPipes = 0;
    for (int u = 0; u < n; u++) {
        for (int v = u + 1; v < n; v++) {
            if (A[u][v] == 1) {
                pipeU[numPipes] = u;
                pipeV[numPipes] = v;
                numPipes++;
            }
        }
    }
    long long detCalls = 0, groupsChecked = 0, plans2 = 0;
    long long plans1 = countPlansDet(n, A, detCalls);
    int chosen[MAX_RES];
    searchGroups(0, 0, n, numPipes, pipeU, pipeV, chosen, groupsChecked, plans2);
    cout << "Plans: " << plans1 << " (Method 1, det calls " << detCalls
         << ") and " << plans2 << " (Method 2, groups checked "
         << groupsChecked << ")" << endl << endl;
}

void runAll(int id) {
    long long sig0 = runPart0(id);
    runPart1(id);
    runShare(id);
    cout << endl;
    long long sig3 = runPart3(id, true);
    long long sig4 = runPart4(id, true);
    long long sig5 = runPart5(id, true);
    long long sig6 = 0, finalSig = 0;
    runPart6(id, true, sig6, finalSig);
    long long s0, sig1, sig2;
    getEarlySigs(id, s0, sig1, sig2);
    cout << "P0 SIGNATURE = " << sig0 << endl;
    cout << "P1 SIGNATURE = " << sig1 << endl;
    cout << "P2 SIGNATURE = " << sig2 << endl;
    cout << "P3 SIGNATURE = " << sig3 << endl;
    cout << "P4 SIGNATURE = " << sig4 << endl;
    cout << "P5 SIGNATURE = " << sig5 << endl;
    cout << "P6 SIGNATURE = " << sig6 << endl;
    cout << "FINAL = " << finalSig << endl << endl;
}

void runSign(int id) {
    long long sig0, sig1, sig2;
    getEarlySigs(id, sig0, sig1, sig2);
    long long sig3 = runPart3(id, false);
    long long sig4 = runPart4(id, false);
    long long sig5 = runPart5(id, false);
    long long sig6 = 0, finalSig = 0;
    runPart6(id, false, sig6, finalSig);
    cout << "P0 SIGNATURE = " << sig0 << endl;
    cout << "P1 SIGNATURE = " << sig1 << endl;
    cout << "P2 SIGNATURE = " << sig2 << endl;
    cout << "P3 SIGNATURE = " << sig3 << endl;
    cout << "P4 SIGNATURE = " << sig4 << endl;
    cout << "P5 SIGNATURE = " << sig5 << endl;
    cout << "P6 SIGNATURE = " << sig6 << endl;
    cout << "FINAL = " << finalSig << endl << endl;
}

void printHelp() {
    cout << "Commands:" << endl;
    cout << "  ID n          - set ID (0 to 999999) and print Part 0" << endl;
    cout << "  PARAMS        - print Part 0" << endl;
    cout << "  PEOPLE        - print Part 1" << endl;
    cout << "  SHARE         - print Part 2" << endl;
    cout << "  TANKER        - print Part 3" << endl;
    cout << "  MAP           - print Part 4" << endl;
    cout << "  PIPES         - print Part 5" << endl;
    cout << "  REPORT        - print Part 6" << endl;
    cout << "  FIND code     - find a mohalla by code" << endl;
    cout << "  TESTMAP r c   - test Part 4 on a custom r x c map" << endl;
    cout << "  TESTPIPES n m - test Part 5 on a custom network" << endl;
    cout << "  ALL           - print Parts 0 to 6 and all signatures" << endl;
    cout << "  SIGN          - print signatures P0 to P6 and FINAL" << endl;
    cout << "  HELP          - list the commands" << endl;
    cout << "  QUIT          - stop the program" << endl << endl;
}

void handleIdCmd(int wordCount, const char words[][MAX_LINE], int &ID) {
    if (wordCount < 2) {
        cout << "ERROR: missing value" << endl;
        return;
    }
    if (wordCount > 2) {
        cout << "ERROR: unknown command" << endl;
        return;
    }
    bool ok = false;
    long long val = parseNumber(words[1], ok);
    if (!ok) {
        cout << "ERROR: bad number" << endl;
        return;
    }
    if (val < 0 || val > 999999) {
        cout << "ERROR: ID must be from 0 to 999999" << endl;
        return;
    }
    ID = (int)val;
    runPart0(ID);
}

void handleTwoNumCmd(int cmdCode, int wordCount, const char words[][MAX_LINE], int ID) {
    if (wordCount < 3) {
        cout << "ERROR: missing value" << endl;
        return;
    }
    bool okA = false, okB = false;
    long long a = parseNumber(words[1], okA);
    long long b = parseNumber(words[2], okB);
    if (!okA || !okB) {
        cout << "ERROR: bad number" << endl;
        return;
    }
    if (cmdCode == 10) {
        runTestMap(ID, (int)a, (int)b);
    } else {
        runTestPipes((int)a, (int)b);
    }
}

void dispatchCmd(int cmdCode, int wordCount, const char words[][MAX_LINE], int &ID) {
    long long sig6 = 0, finalSig = 0;
    switch (cmdCode) {
        case 1: handleIdCmd(wordCount, words, ID); break;
        case 2: runPart0(ID); break;
        case 3: runPart1(ID); break;
        case 4: runShare(ID); break;
        case 5: runPart3(ID, true); break;
        case 6: runPart4(ID, true); break;
        case 7: runPart5(ID, true); break;
        case 8: runPart6(ID, true, sig6, finalSig); break;
        case 9:
            if (wordCount < 2) {
                cout << "ERROR: missing value" << endl;
            } else {
                runFind(ID, words[1]);
            }
            break;
        case 10:
        case 11: handleTwoNumCmd(cmdCode, wordCount, words, ID); break;
        case 12: runAll(ID); break;
        case 13: runSign(ID); break;
        case 14: printHelp(); break;
    }
}

void runCommands() {
    char line[MAX_LINE];
    char words[MAX_WORDS][MAX_LINE];
    int ID = -1;
    while (cin.getline(line, MAX_LINE)) {
        cout << ">> " << line << endl;
        toUpperText(line);
        int wordCount = splitWords(line, words, MAX_WORDS);
        if (wordCount == 0) {
            continue;
        }
        int cmdCode = getCommandCode(words[0]);
        if (cmdCode == 0) {
            cout << "ERROR: unknown command" << endl;
            continue;
        }
        if (cmdCode != 1 && cmdCode != 14 && cmdCode != 15 && ID == -1) {
            cout << "ERROR: give ID first" << endl;
            continue;
        }
        if (cmdCode == 15) {
            return;
        }
        dispatchCmd(cmdCode, wordCount, words, ID);
    }
}

int main() {
    cout << "KAREZ-26 by Tahreem Deedar, CMS ID 608531." << endl;
    runCommands();
    return 0;
}

