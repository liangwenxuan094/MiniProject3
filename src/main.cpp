#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

static int clamp255(int x) {
    if (x < 0) return 0;
    if (x > 255) return 255;
    return x; }

static int applyFilterAt(const vector<vector<int>>& img, int r, int c, const string& filter) {
    int vals[9], k = 0;
    for (int dr = -1; dr <= 1; dr++)
    for (int dc = -1; dc <= 1; dc++)
    vals[k++] = img[r + dr][c + dc];

    if (filter == "median") {
    sort(vals, vals + 9);
    return vals[4];  } else { 
    int sum = 0;
    for (int i = 0; i < 9; i++) sum += vals[i];
    return sum / 9;}}

static vector<vector<int>> denoiseOnce(const vector<vector<int>>& img, const string& filter) {
int rows = (int)img.size();
int cols = (int)img[0].size();
    vector<vector<int>> out = img;
    for (int r = 1; r < rows - 1; r++) {
    for (int c = 1; c < cols - 1; c++) {
    out[r][c] = clamp255(applyFilterAt(img, r, c, filter));} }
    return out; }
int main(int argc, char* argv[]) {
    if (argc != 3 && argc != 5) {
     cout << "Usage:\n"
     << "  denoise <input.txt> <output.txt>\n"
     << "  denoise <input.txt> <output.txt> <mean|median> <iterations>\n";
    return 0;}

    string inPath = argv[1], outPath = argv[2];
    string filter = "mean";
int iters = 1;
    if (argc == 5) {
    filter = argv[3];
     iters = max(1, atoi(argv[4]));
    if (filter != "mean" && filter != "median") {
    cout << "Filter must be 'mean' or 'median'\n";
    return 0;} }
    ifstream fin(inPath);
    if (!fin) { cout << "annot open input file\n"; return 0; }
int rows, cols;
    fin >> rows >> cols;
    if (!fin || rows <= 0 || cols <= 0) { cout << "Error: bad header\n"; return 0; }
    vector<vector<int>> img(rows, vector<int>(cols));
    for (int r = 0; r < rows; r++)
     for (int c = 0; c < cols; c++)
    fin >> img[r][c];
    for (int i = 0; i < iters; i++) img = denoiseOnce(img, filter);
    ofstream fout(outPath);
    if (!fout) { cout << "cannot open output file\n"; return 0; }

    fout << rows << " " << cols << "\n";
    for (int r = 0; r < rows; r++) {
    for (int c = 0; c < cols; c++) {
    fout << img[r][c] << (c + 1 == cols ? "" : " ");  }
    fout << "\n"; }
    cout << "Wrote output to " << outPath << " using " << filter << " x" << iters << "\n";
    return 0;}