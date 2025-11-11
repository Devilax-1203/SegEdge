#include "segmentGraph.h"
using namespace std;

void checkMinSize(DSU& segment, vector<vector<int>> edges,int mini){
    for(auto it:edges){
        int a=segment.findPar(it[1]),b=segment.findPar(it[2]);

        if(a!=b && (segment.size[a]<mini  ||  segment.size[b]<mini)){
            segment.UnionBySize(a,b);
        }
    }
}

pixel getRandomRGB(){
    pixel x;
    x.r=(char)rand()%256;
    x.g=(char)rand()%256;
    x.b=(char)rand()%256;
    return x;
}


void assignRGB(ppm& img, DSU& segment) {
    int h = img.get_height(), w = img.get_width();
    vector<pixel> rgbs(h * w);
    for (int i = 0; i < h * w; i++) rgbs[i] = getRandomRGB();

    unordered_set<int> uniqueComponents;
    for (int i = 0; i < h * w; i++) {
        uniqueComponents.insert(segment.findPar(i));
    }
    cout << "Number of unique components: " << uniqueComponents.size() << endl;

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int comp = segment.findPar(y * w + x);
            img.set_pixel(x, y, rgbs[comp]);
        }
    }
}

int main(){
    ppm image;
    double sigma=0.5;
    int kernel = 3;

    if (image.readPPM("input.ppm"))
    {
        applyGaussianBlur(image, kernel, sigma);
        vector<vector<int>> edges=setEdges(image);
        DSU segmentation=segmentGraph(image,edges,500);//K=0.5
        checkMinSize(segmentation,edges,20);//MINI SIZE=300
        assignRGB(image,segmentation);
        image.writePPM("trial_1.ppm");
    }
    return 0;
}
