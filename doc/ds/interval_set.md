---
title: IntervalSet
documentation_of: //include/gwen/ds/interval_set.hpp
---

# IntervalSet

整数の集合を、互いに重ならず隣接もしない最大半開区間 $[l, r)$ にまとめ、`std::set` に左端順で保持します。区間の端点だけを保持するため、空間計算量は区間数 $n$ に対して $O(n)$ です。

端点の型を `T` とします。`value_type` は左端と右端の組 `std::pair<T, T>`、`const_iterator` は区間を読み取るイテレータです。`length_type` は `std::make_unsigned_t<T>` で、`T` の最小値から最大値にまたがる半開区間の長さも表せます。`T` の最大値は区間の右端として使えます。

更新によって消えたり端点が変わったりした区間のイテレータは無効になります。その他の区間のイテレータは引き続き使えます。

## **コンストラクタ**

```cpp
IntervalSet<T>()
```

空集合を構築します。`T` の既定値は `gwen::i64` です。

**制約**

- `T` は `std::integral` を満たし、`bool` や cv 修飾型を除きます。

**計算量**

- $O(1)$

## **insert**

```cpp
length_type insert(T left, T right)
length_type insert(T x)
```

$[left, right)$ または整数 $x$ を追加し、重なる区間と隣接する区間を結合します。新たに集合に加わった整数の個数を返します。追加する区間が空の場合や、指定した整数がすべて集合に含まれていた場合は $0$ を返します。

**制約**

- 区間の追加では $left \leq right$。
- 点の追加では $x$ は `T` の最大値未満。最大値を渡すと `std::out_of_range` を送出します。

**計算量**

- 区間の追加は $O(\log(n + 1) + k)$。$k$ は追加範囲と重なるか隣接する既存区間の個数です。
- 点の追加は $O(\log(n + 1))$。

## **erase**

```cpp
length_type erase(T left, T right)
length_type erase(T x)
```

$[left, right)$ に含まれる整数、または整数 $x$ を取り除きます。必要に応じて区間を縮めたり分割したりします。実際に取り除いた整数の個数を返します。削除する区間が空の場合や、指定した整数が集合に一つも含まれていない場合は $0$ を返します。

**制約**

- 区間の削除では $left \leq right$。
- 点の削除では型の範囲内の任意の値を指定できます。

**計算量**

- 区間の削除は $O(\log(n + 1) + k)$。$k$ は削除範囲と重なる既存区間の個数です。
- 点の削除は $O(\log(n + 1))$。

## **contains**

```cpp
bool contains(T x) const
bool contains(T left, T right) const
```

整数 $x$、または $[left, right)$ のすべての整数が集合に含まれる場合に `true` を返します。空区間に対しては常に `true` を返します。

**制約**

- 区間の判定では $left \leq right$。
- 点の判定では型の範囲内の任意の値を指定できます。

**計算量**

- $O(\log(n + 1))$

## **find**

```cpp
const_iterator find(T x) const
```

$x$ を含む最大区間のイテレータを返します。$x$ が集合に含まれていなければ `end()` を返します。

**制約**

- 型の範囲内の任意の値を指定できます。

**計算量**

- $O(\log(n + 1))$

## **mex**

```cpp
T mex(T x = 0) const
```

$x$ 以上で集合に含まれない最小の整数を返します。$x$ が含まれていれば該当区間の右端、含まれていなければ $x$ を返します。

**制約**

- 型の範囲内の任意の値を指定できます。

**計算量**

- $O(\log(n + 1))$

## **begin / end**

```cpp
const_iterator begin() const
const_iterator end() const
```

`begin()` は最も左にある区間を指し、`end()` は区間列の終端を指します。空集合では両者が等しくなります。

**制約**

- なし。

**計算量**

- いずれも $O(1)$。

## **size**

```cpp
usize size() const
```

保持している区間の個数を返します。

**制約**

- なし。

**計算量**

- $O(1)$

## **empty**

```cpp
bool empty() const
```

集合が空の場合に `true` を返します。

**制約**

- なし。

**計算量**

- $O(1)$

## 使用例

```cpp
#include <iostream>

#include "gwen/ds/interval_set.hpp"

int main() {
    gwen::IntervalSet<> intervals;
    intervals.insert(1, 3);
    intervals.insert(3, 5);  // [1, 5) に結合される
    intervals.erase(2);     // [1, 2) と [3, 5) に分かれる

    std::cout << intervals.mex(1) << '\n';  // 2
    for (const auto& [left, right] : intervals) {
        std::cout << left << ' ' << right << '\n';
    }
}
```
