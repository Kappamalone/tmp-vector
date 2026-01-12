// https://www.slamecka.cz/posts/2021-03-17-cpp-metaprogramming-exercises-1/
//
// This is a set of exercises for type level programming in C++, suitable for
// beginners or as a refresher for intermediate programmers.
//
// Scope:
// - Most exercises in this set are confined to vectors of integers for simplicity.
// - Exercises are centered around basic functional techniques since they are easy to express with template metaprogramming.
//
// How to solve it:
// - You should be able to compile with gcc version 10.2, g++ --std=c++20 typelevel_set1.cpp
// - You should understand the requested behaviours from static_assert-s,
//   except for print, which comes with a test in main().
// - Tests are commented-out and you should uncomment them as you go.
// - You might want to read some introductory material before attempting these:
//
//   https://en.cppreference.com/w/cpp/language/templates
//
//   https://en.cppreference.com/w/cpp/language/parameter_pack
//
//   https://en.cppreference.com/w/cpp/language/template_parameters
//      in this set we'll only see non-type template parameters and type template parameters
//
//   https://en.cppreference.com/w/cpp/header/type_traits
//
//   https://en.cppreference.com/w/cpp/language/partial_specialization
//      also see https://stackoverflow.com/questions/17005985/what-is-the-partial-ordering-procedure-in-template-deduction
//

#include <iostream>
#include <type_traits>

namespace {

  /**
   * 1. Define Vector, a template level list of integers.
   * Hint: Use non-type template parameter pack.
   */

  template <int... Ns>
  struct Vector {
    
  };

  // Your code goes here:
  // ^ Your code goes here

  static_assert(std::is_same_v<Vector<1,2>, Vector<1,2>>);


  /**
   * 2. Define function print() that prints Vector-s.
   * Example: print(Vector<1,2,3>{}); // prints "1 2 3" (newline)
   * See main() below.
   */

  // how does the compiler know that the second template is more correct than
  // this one for non empty non-type parameter packs?
  template <bool Newline=false, int... Ns>
  void print(Vector<Ns...>) {
    if (Newline) {
      std::cout << "\n";
    }
  }

  template <int N, int... Ns>
  void print(Vector<N, Ns...>) {
    std::cout << N << " ";
    print<true>(Vector<Ns...>{});
  }
  

  // Your code goes here:
  // ^ Your code goes here


  /**
   * 3. Define Prepend.
   * Hint: Use `using type = ...` inside a struct that has both non-type and type template parameters.
   */

  // Your code goes here:
  // ^ Your code goes here
  
  template <int N, typename V>
  struct Prepend {};

  // partial specialisation is pattern matching on types
  template <int N, int... Ns>
  struct Prepend<N, Vector<Ns...>> {
    using type = Vector<N, Ns...>;
  };

  static_assert(std::is_same_v<Prepend<1, Vector<2,3>>::type, Vector<1,2,3>>);


  /**
   * 4. Define PrependT that can be used without ::type.
   * Hint: See how enable_if_t is defined in terms of enable_if.
   *
   * This technique is not used further to reduce boilerplate.
   */

  // Your code goes here:
  // ^ Your code goes here
  template <int N, typename V>
  using PrependT = Prepend<N, V>::type;

  static_assert(std::is_same_v<PrependT<1, Vector<2,3>>, Vector<1,2,3>>);


  /**
   * 5. Define Append.
   */

  // Your code goes here:
  // ^ Your code goes here

  template <int N, typename V>
  struct Append {};

  template <int N, int... Ns>
  struct Append<N, Vector<Ns...>> {
    using type = Vector<Ns..., N>;
  };

  static_assert(std::is_same_v< Append<4, Vector<1,2,3>>::type , Vector<1,2,3,4> >);


  /**
   * 6. Define PopBack.
   */

  // Your code goes here:
  // ^ Your code goes here

  template <typename V>
  struct PopBack {};

  template <int N>
  struct PopBack<Vector<N>> {
    using type = Vector<>;
  };

  // deducable contexts...

  template <int N, int... Ns>
  struct PopBack<Vector<N, Ns...>> {
    // what's up with the "typename" that the compiler asked me to write?
    using type = Prepend<N, typename PopBack<Vector<Ns...>>::type>::type;
  };

  static_assert(std::is_same_v<PopBack<Vector<1,2,3,4>>::type , Vector<1,2,3>>);


  /**
   * 7. Define RemoveFirst, that removes the first occurence of element R from vector V.
   */

  template <int Remove, typename V> struct RemoveFirst {};

  template <int Remove>
  struct RemoveFirst<Remove, Vector<>> {
    using type = Vector<>;
  };
  
  template <int Remove, int N, int... Ns>
  struct RemoveFirst<Remove, Vector<N, Ns...>> {
    using type = PrependT<N, typename RemoveFirst<Remove, Vector<Ns...>>::type>;
  };

  template <int Remove, int... Ns>
  struct RemoveFirst<Remove, Vector<Remove, Ns...>> {
    using type = Vector<Ns...>;
  };

  // Your code goes here:
  // ^ Your code goes here

  static_assert(std::is_same_v<RemoveFirst<1, Vector<1,1,2>>::type, Vector<1,2>>);
  static_assert(std::is_same_v<RemoveFirst<3, Vector<1,1,2>>::type, Vector<1,1,2>>);
  static_assert(std::is_same_v<RemoveFirst<3, Vector<>>::type, Vector<>>);


  /**
   * 8. Define RemoveAll, that removes all occurences of element R from vector V.
   */

  // Your code goes here:
  // ^ Your code goes here
  template <int N, typename V> struct RemoveAll {};

  template <int Remove>
  struct RemoveAll<Remove, Vector<>> {
    using type = Vector<>;
  };

  template <int Remove, int N, int... Ns>
  struct RemoveAll<Remove, Vector<N, Ns...>> {
    using type = PrependT<N, typename RemoveAll<Remove, Vector<Ns...>>::type>;
  };

  template <int Remove, int... Ns>
  struct RemoveAll<Remove, Vector<Remove, Ns...>> {
    using type = RemoveAll<Remove, typename RemoveAll<Remove, Vector<Ns...>>::type>::type;
  };

  static_assert(std::is_same_v<RemoveAll<9, Vector<1,9,2,9,3,9>>::type, Vector<1,2,3>>);


  /**
   * 9. Define Length.
   * Hint: Use `static constexpr int value = ...` inside the struct.
   */

  // Your code goes here:
  // ^ Your code goes here

  template <typename T> struct Length {};

  template <>
  struct Length<Vector<>> {
    static constexpr int value = 0;
  };

  template <int N, int... Ns>
  struct Length<Vector<N, Ns...>> {
    static constexpr int value = 1 + Length<Vector<Ns...>>::value;
    // static constexpr int value = sizeof...(Ns);
  };
  
  static_assert(Length<Vector<>>::value == 0);
  static_assert(Length<Vector<1,2,3>>::value == 3);


  /**
   * 10. Define length, which works like Length<V>::value.
   * Hint: See how is_same_v is defined in terms of is_same.
   */

  
  // "variable template"
  template <typename T>
  // using length = Length<T>::value;
  constexpr int length = Length<T>::value;
 

  static_assert(length<Vector<>> == 0);
  static_assert(length<Vector<1,2,3>> == 3);


  /**
   * 11. Define Min, that stores the minimum of a vector in its property `value`.
   */

  // Your code goes here:
  // ^ Your code goes here

  template <typename T> struct Min {};

  template <int N>
  struct Min<Vector<N>> {
    static constexpr int value = N;
  };

  template <int N, int... Ns>
  struct Min<Vector<N, Ns...>> {
    static constexpr int value = N <Min<Vector<Ns...>>::value ? N : Min<Vector<Ns...>>::value;
  };

  static_assert(Min<Vector<3,1,2>>::value == 1);
  static_assert(Min<Vector<1,2,3>>::value == 1);
  static_assert(Min<Vector<3,2,1>>::value == 1);


  /**
   * 12. Define Sort.
   */

  // Your code goes here:
  // ^ Your code goes here

  // general idea:
  // one pass of a bubble sort guarantees that the the last element is in it's correct position
  // worst case scenario we do N of these passes, where N = length

  template <typename V> struct OnePass {};

  template <int... Ns>
  struct OnePass<Vector<Ns...>> {
    using type = Vector<Ns...>;
  };

  template <int N1, int N2, int... Ns>
  struct OnePass<Vector<N1, N2, Ns...>> {
    static constexpr int smaller = N1 <= N2 ? N1 : N2;
    static constexpr int greater = N1 >= N2 ? N1 : N2;
    using type = PrependT<smaller, typename OnePass<Vector<greater, Ns...>>::type>;
  };

  template <int N, typename T>
  struct DoPass {};

  template <int... Ns>
  struct DoPass<0, Vector<Ns...>> {
    using type = Vector<Ns...>;
  };

  template <int N, int... Ns>
  struct DoPass<N, Vector<Ns...>> {
    using type = DoPass<N - 1, typename OnePass<Vector<Ns...>>::type>::type;
  };

  template <typename T>
  struct Sort {};

  template <int... Ns>
  struct Sort<Vector<Ns...>> {
    using type = DoPass<length<Vector<Ns...>>, Vector<Ns...>>::type;
  };


  static_assert(std::is_same_v<OnePass<Vector<4,1,2,5,6,3>>::type, Vector<1,2,4,5,3,6>>);
  static_assert(std::is_same_v<Sort<Vector<4,1,2,5,6,3>>::type, Vector<1,2,3,4,5,6>>);
  static_assert(std::is_same_v<Sort<Vector<3,3,1,1,2,2>>::type, Vector<1,1,2,2,3,3>>);
  static_assert(std::is_same_v<Sort<Vector<2,2,1,1,3,3>>::type, Vector<1,1,2,2,3,3>>);


  /**
   * 13. Define Uniq.
   */

  // Your code goes here:
  // ^ Your code goes here

  template <typename T> struct Uniq { using type = T; };

  template <int Same, int... Ns>
  struct Uniq<Vector<Same, Same, Ns...>> {
    using type = Uniq<Vector<Same, Ns...>>::type;
  };

  template <int N1, int N2, int... Ns>
  struct Uniq<Vector<N1, N2, Ns...>> {
    using type = PrependT<N1, typename Uniq<Vector<N2, Ns...>>::type>;
  };


  static_assert(std::is_same_v<Uniq<Vector<1,1,2,2,1,1>>::type, Vector<1,2,1>>);


  /**
   * 14. Define type Set.
   */

  // Your code goes here:
  // ^ Your code goes here
  
  template <int... Ns>
  struct Set {
    using type = Uniq<typename Sort<Vector<Ns...>>::type>::type;
  };

  static_assert(std::is_same_v<Set<2,1,3,1,2,3>::type, Set<1,2,3>::type>);


  /**
   * 15. Define SetFrom.
   */

  // Your code goes here:
  // ^ Your code goes here

  template <typename T>
  struct SetFrom {};

  template <int... Ns>
  struct SetFrom<Vector<Ns...>> {
    using type = Set<Ns...>::type;
  };


  static_assert(std::is_same_v<SetFrom<Vector<2,1,3,1,2,3>>::type, Set<1,2,3>::type>);



  /**
   * 16. Define Get for Vector.
   * Provide an improved error message when accessing outside of Vector bounds.
   */

  // Your code goes here:
  // ^ Your code goes here

  template <int Idx, typename T> struct Get{};

  template <int N, int... Ns>
  struct Get<0, Vector<N, Ns...>> {
    static constexpr int value = N;
  };

  template <int Idx, int N, int... Ns>
  struct Get<Idx, Vector<N, Ns...>> {
    static constexpr int value = Get<Idx-1, Vector<Ns...>>::value;
  };

  template <int Idx>
  struct Get<Idx, Vector<>> {
    static_assert(false, "idx out of bounds");
  };

  
  static_assert(Get<0, Vector<0,1,2>>::value == 0);
  static_assert(Get<1, Vector<0,1,2>>::value == 1);
  static_assert(Get<2, Vector<0,1,2>>::value == 2);
  // static_assert(Get<9, Vector<0,1,2>>::value == 2); // How good is your error message?


  /**
   * 17. Define BisectLeft for Vector.
   * Given n and arr, return the first index i such that arr[i] >= n.
   * If it doesn't exist, return the length of the array.
   *
   * Don't worry about complexity but aim for the binary search pattern.
   *
   * Hint: You might find it convenient to define a constexpr helper function.
   */

  // Your code goes here:
  // ^ Your code goes here

  // static_assert(BisectLeft<  3, Vector<0,1,2,3,4>>::value == 3);
  // static_assert(BisectLeft<  3, Vector<0,1,2,4,5>>::value == 3);
  // static_assert(BisectLeft<  9, Vector<0,1,2,4,5>>::value == 5);
  // static_assert(BisectLeft< -1, Vector<0,1,2,4,5>>::value == 0);
  // static_assert(BisectLeft<  2, Vector<0,2,2,2,2,2>>::value == 1);


  /**
   * 18. Define Insert for Vector, it should take position, value and vector.
   * Don't worry about bounds.
   * Hint: use the SFINAE Enable trick, e.g.
   *   template<typename X, typename Enable = void> struct Foo;
   *   template<typename X> struct<std::enable_if_t<..something      about X..>> Foo {...};
   *   template<typename X> struct<std::enable_if_t<..something else about X..>> Foo {...};
   */

  // Your code goes here:
  // ^ Your code goes here

  // static_assert(std::is_same_v<Insert<0, 3, Vector<4,5,6>>::type, Vector<3,4,5,6>>);
  // static_assert(std::is_same_v<Insert<1, 3, Vector<4,5,6>>::type, Vector<4,3,5,6>>);
  // static_assert(std::is_same_v<Insert<2, 3, Vector<4,5,6>>::type, Vector<4,5,3,6>>);
  // static_assert(std::is_same_v<Insert<3, 3, Vector<4,5,6>>::type, Vector<4,5,6,3>>);

}

int main()
{
  print(Vector<>{});
  print(Vector<1>{});
  print(Vector<1,2,3,4,5,6>{});
  // std::cout << typeid(Vector<1,2,3,4,5,6>{}).name() << '\n';
  std::cout << "hello world" << "\n";
}
