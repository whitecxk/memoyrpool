#pragma once
#include "common.h"
#include <map>
#include <mutex>

namespace memoryPool
{

class PageCache
{
public:
    static const size_t PAGE_SIZE = 4096; // 4K页大小

    static PageCache& getInstance()
    {
        static PageCache instance;
        return instance;
    }

    // 分配指定页数的span
    void* allocateSpan(size_t numPages);

    // 释放span
    void deallocateSpan(void* ptr, size_t numPages);

private:
    PageCache() = default;

    // 向系统申请内存
    void* systemAlloc(size_t numPages); 
private:
    struct Span
    {
        void*  pageAddr; // 页起始地址
        size_t numPages; // 页数
        Span*  next;     // 链表指针
    };

    // 按页数管理空闲span，不同页数对应不同Span链表
    std::map<size_t, Span*> freeSpans_;           // 0 1 2 3 4 '''
                                                  /* | | | | |
                                                     | | | | |
                                                     | | | | |
                                                     ' ' ' ' ' 说明这个freeSpan_中的Span*是一个链表头节点*/
    // 页号到span的映射，用于回收
    std::map<void*, Span*> spanMap_;
    //意味着所有由页缓存分配的页都会在spanMap有记录，包括空闲的页，而freeSpans中正是说明哪些页是由页缓存系统分配的但是还没有使用
    std::mutex mutex_;
};

} 