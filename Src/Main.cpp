// #include <Test/File.h>
// #include <Test/UnionFindSet.h>
// #include <Test/Heap.h>
// #include <Test/RangeAggregateList.h>

#include <JK-Container/Include/Array.h>

auto main() noexcept -> int
{
   // TestFile();
   // TestUnionFindSet();
   // TestHeap();
   // TestRangeAggregateList();
   JK::Array<int, 2u, 2u> a();
   a[0, 0] = 0;
   a[0, 1] = 1;
   a[1, 0] = 2;
   a[1, 1] = 3;
   printf("%i%i%i%i\n", a[0, 0], a[0, 1], a[1, 0], a[1, 1]);

   return 0;
}
