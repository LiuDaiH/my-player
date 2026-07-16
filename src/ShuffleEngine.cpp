#include "ShuffleEngine.h"
#include <QRandomGenerator>

ShuffleEngine::ShuffleEngine()
{
}

void ShuffleEngine::generate(int count){
    order.clear();
    for(int i = 0; i < count; i++){
        order.append(i);
    }
    for(int i = count - 1; i > 0; i--){
        int j = QRandomGenerator::global()->bounded(i + 1);
        order.swapItemsAt(i, j);
    }
    cursor = 0;
}

void ShuffleEngine::next(){
    if(order.isEmpty()) return;
    cursor++;
    if(cursor >= order.size()) cursor = 0;
}

void ShuffleEngine::prev(){
    if(order.isEmpty()) return;
    cursor--;
    if(cursor < 0) cursor = order.size() - 1;
}
