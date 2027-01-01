#!/usr/local/bin/descartes

//? <include sys>;

// test append & reverse

//?<tron>;

<append #X () #X >;
<append (#A : #Z) (#A : #X)  #Y>
	<append #Z #X #Y >;

<test1 append> 
	<append #x (a b c) (d e f)> <!>
	::sys<writenl test1 append OK>;
<test1 append>
	::sys<writenl test1 append "*NG*">;

<test2 append>
	<append (a b c d e f ) (a b c) #Y> <!>
	::sys<writenl test2 append OK>;
<test2 append>
	::sys<writenl test2 append "*NG*">;


<reverse () ()>;
<reverse #r (#x: #l)>	
	<reverse #r1 #l>
	<append #r #r1 (#x)>;


<test3 reverse> 
	<reverse #rv (a b c d e f)> <!>
	::sys<writenl test3 reverse OK>;
<test3 reverse> 
	::sys<writenl test3 reverse "*NG*">;
<test4 reverse>
	<reverse (a b c d e f) #rv> <!>
	::sys<writenl test4 reverse OK>;
<test4 reverse> 
	::sys<writenl test4 reverse "*NG*">;


// test comment

<ap () #X #X>;
<ap (#A : /* comment */ #X)  #Y  (#A : #Z)>	
	<ap #X #Y #Z>;// comment

// comment
<rev () ()>;
<rev (#x: #l) #r>	
	<rev #l #r1>
	</* comment */ ap #r1 (#x) #r>;

<test5 comment>
	<rev #rv (a b c d e f)/* comment/* comment */ */> <!>
	::sys<writenl test5 comment OK>;
<test5 comment>
	::sys<writenl test5 comment "*NG*">;
<test6 comment>
<rev // comment
(a b c d e f) #rv><!>
	::sys<writenl test6 comment OK>;
<test6 comment>
	::sys<writenl test6 comment "*NG*">;
	

// test args

<test7 args>
	::sys<args #x>
	::sys<eq #x1 "test.pl"> <!>
//	::sys<writenl test7 args #x>
	::sys<writenl test7 args OK>;
<test7 args> 
	::sys<args #x>
	::sys<writenl test7 args #x>
	::sys<writenl test7 args "*NG*">;

// test include
//?::sys<DLIBPATH "test.d/:.">;
//?::sys<DLIBPATH #path>;
?<include list>;

<test8 include>
	<unify list <append #x (a b) (c d)>> <!>
	::sys<writenl test8 include OK>;
<test8 include> 
	::sys<writenl test8 include "*NG*">;

<test9 include>
	::list <append #x (a b) (c d)> <!>
	::sys<writenl test9 include OK>;
<test9 include> 
	::sys<writenl test9 include "*NG*">;

<test10 include>
	::list <reverse (a bc d e f g h i j k l) #x> <!>
	::sys<writenl test10 include OK>;
<test10 include> 
	::sys<writenl test10 include "*NG*">;

<test11 include>
	<unify list <reverse #x (a bc d e f g h i j k l)>> <!>
	::sys<writenl test11 include OK>;
<test11 include> 
	::sys<writenl test11 include "*NG*">;





// test module
<test12 module>
	<module #x> <!>
 	::sys<writenl test12 module OK>;
<test12 module>
 	::sys<writenl test12 module "*NG*">;

// test obj

<test13 obj>
	::penguin <swim> <!>
 	::sys<writenl test13 obj OK>;
<test13 obj>
 	::sys<writenl test13 obj "*NG*">;
<test14 obj>
	<not ::penguin <fly>> <!>
 	::sys<writenl test14 obj OK>;
<test14 obj>
 	::sys<writenl test14 obj "*NG*">;

::<bird
	<fly>;
	<walk>;
>;

::<penguin
	<fly>	<!><false>;
	<swim>;
	inherit bird;
>;

::<hawk
	inherit bird;
>;


<test15 token>
	::sys <openr tmptokenfile 
		<TOKEN #x "abc" { <N _> } "cd" >
	>
 	::sys<writenl test15 token OK>
	;
<test15 token>
 	::sys<writenl test15 token "*NG*">;

<test16 char>
	::sys <char #x "abcdefghijklmn">
	::sys <car #y #x>
	::sys <eq a #y>
 	::sys<writenl test16 char OK>
	;
<test16 char>
 	::sys<writenl test16 char "*NG*">
	;

<test17 compare>
	<#y=1>
	<#z=7>
	<compare not ((#y > 1) or (#z < 3))>
	::sys<writenl test17 compare OK>
	;
<test17 compare>
 	::sys<writenl test17 compare "*NG*">
	;
<test18 comparef>
	<#y=1>
	<#z=7>
	<comparef not ((#y > 1.2) or (#z < 3.0))>
	::sys<writenl test18 comparef OK>
	;
<test18 comparef>
 	::sys<writenl test18 comparef "*NG*">
	;
<test19 compare>
	<#y=1>
	<#z=7>
	<compare (#y > 0) and not (#z < 3.0)>
	::sys<writenl test19 compare OK>
	;
<test19 compare>
 	::sys<writenl test19 compare "*NG*">
	;
<test20 comparef>
	<#y=1>
	<#z=7>
	<comparef (#y > 0.2) and not (#z < 3.0)>
	::sys<writenl test20 comparef OK>
	;
<test20 comparef>
 	::sys<writenl test20 comparef "*NG*">
	;
<test21 compare>
	<#y=1>
	<#z=7>
	<compare not(not 1=1)>
	::sys<writenl test21 compare OK>
	;
<test21 compare>
 	::sys<writenl test21 compare "*NG*">
	;
<test22 comparef>
	<#y=1>
	<#z=7>
	<compare not(not 2.3=2.3)>
	::sys<writenl test22 comparef OK>
	;
<test22 comparef>
 	::sys<writenl test22 comparef "*NG*">
	;

// test urlencode and http policy checks (no network access needed)
<test26 urlencode>
	::sys <urlencode #e "a b&c=d/"> <!>
	::sys <eq #e "a%20b%26c%3Dd%2F"> <!>
	::sys<writenl test26 urlencode OK>;
<test26 urlencode>
	::sys<writenl test26 urlencode "*NG*">;

<test27 http>
	::sys <http GET "http://example.com/" () "" #s #h #b> <!>
	::sys<writenl test27 http "*NG*">;
<test27 http>
	::sys<writenl test27 http OK>;

<test28 http>
	::sys <http GET "https://user:pass@example.com/" () "" #s #h #b> <!>
	::sys<writenl test28 http "*NG*">;
<test28 http>
	::sys<writenl test28 http OK>;

<test29 http>
	::sys <http GET "https://example.com/" ("Host: evil.example") "" #s #h #b> <!>
	::sys<writenl test29 http "*NG*">;
<test29 http>
	::sys<writenl test29 http OK>;

<test30 http>
	::sys <http TRACE "https://example.com/" () "" #s #h #b> <!>
	::sys<writenl test30 http "*NG*">;
<test30 http>
	::sys<writenl test30 http OK>;

<test31 http>
	::sys <http GET "https://example.com/" () "" #s #h #b> <!>
	::sys<writenl test31 http "*NG*">;
<test31 http>
	::sys<writenl test31 http OK>;

// test json and jsonpath
<test32 json>
	::sys <json #v '{"a":1,"b":[1,2.5,"x",true,false,null],"d":"hi\u3042","s":"a\"b\\c\/d"}'> <!>
	::sys <findlist #p "a" #v> <!>
	::sys <cadr #a #p> <!>
	::sys <eq #a 1> <!>
	::sys <jsonpath #b #v ("b" 2)> <!>
	::sys <eq #b "x"> <!>
	::sys <jsonpath #n #v ("b" 1)> <!>
	::sys <eq #n 2.5> <!>
	::sys <jsonpath #d #v ("d")> <!>
	::sys <eq #d "hiあ"> <!>
	::sys <jsonpath #s #v ("s")> <!>
	::sys <eq #s 'a"b\c/d'> <!>
	::sys <jsonpath #t #v ("b" 3)> <!>
	::sys <eq #t true> <!>
	::sys <jsonpath #z #v ("b" 5)> <!>
	::sys <eq #z null> <!>
	::sys<writenl test32 json OK>;
<test32 json>
	::sys<writenl test32 json "*NG*">;

<test33 jsonpath>
	::sys <json #v '{"a":{"b":[10,{"c":"deep"}]},"0":"zero"}'> <!>
	::sys <jsonpath #x #v ("a" "b" 1 "c")> <!>
	::sys <eq #x "deep"> <!>
	::sys <jsonpath #y #v ()> <!>
	::sys <eq #y #v> <!>
	::sys <jsonpath #m #v ("a" "missing")> <!>
	::sys<writenl test33 jsonpath "*NG*">;
<test33 jsonpath>
	::sys<writenl test33 jsonpath OK>;

<test34 json>
	::sys <json #v '{bad}'> <!>
	::sys<writenl test34 json "*NG*">;
<test34 json>
	::sys<writenl test34 json OK>;

<test35 json>
	::sys <strrepeat #op "[" 256> <!>
	::sys <strrepeat #cl "]" 256> <!>
	::sys <concat #deep (#op "1" #cl)> <!>
	::sys <json #v #deep> <!>
	::sys <json #s '"\uD83D\uDE00"'> <!>
	::sys <eq #s "😀"> <!>
	::sys <json #d '{"a":"first","a":"second"}'> <!>
	::sys <findlist #p "a" #d> <!>
	::sys <cadr #x #p> <!>
	::sys <eq #x "first"> <!>
	::sys <json #big '123456789012345678901234567890'> <!>
	::sys <isFloat #big> <!>
	::sys <json #huge '1e9999'> <!>
	::sys <eq #huge "1e9999"> <!>
	::sys<writenl test35 json OK>;
<test35 json>
	::sys<writenl test35 json "*NG*">;

<test36 json>
	::sys <json #v '"\u0000"'> <!>
	::sys<writenl test36 json "*NG*">;
<test36 json>
	::sys<writenl test36 json OK>;

<test37 json>
	::sys <strrepeat #op "[" 257> <!>
	::sys <strrepeat #cl "]" 257> <!>
	::sys <concat #deep (#op "1" #cl)> <!>
	::sys <json #v #deep> <!>
	::sys<writenl test37 json "*NG*">;
<test37 json>
	::sys<writenl test37 json OK>;

<test38 jsonpath>
	::sys <json #v '{"1234567890123456789":"x"}'> <!>
	::sys <jsonpath #r #v (1234567890123456789)> <!>
	::sys<writenl test38 jsonpath "*NG*">;
<test38 jsonpath>
	::sys<writenl test38 jsonpath OK>;

<test39 urldecode>
	::sys <urldecode #d "a%20b%26c%3Dd%2F"> <!>
	::sys <eq #d "a b&c=d/"> <!>
	::sys <urldecode #d2 "100% %zz %2"> <!>
	::sys <eq #d2 "100% %zz %2"> <!>
	::sys <urldecode #d3 "%E3%81%82"> <!>
	::sys <eq #d3 "あ"> <!>
	::sys<writenl test39 urldecode OK>;
<test39 urldecode>
	::sys<writenl test39 urldecode "*NG*">;

<test40 urldecode>
	::sys <urldecode #d "a%00b"> <!>
	::sys<writenl test40 urldecode "*NG*">;
<test40 urldecode>
	::sys<writenl test40 urldecode OK>;

<test41 htmlescape>
	::sys <concat #in ("a&b<c>d" '"' "e" "'" "f")> <!>
	::sys <htmlescape #h #in> <!>
	::sys <eq #h "a&amp;b&lt;c&gt;d&quot;e&#39;f"> <!>
	::sys<writenl test41 htmlescape OK>;
<test41 htmlescape>
	::sys<writenl test41 htmlescape "*NG*">;

<test42 jsonencode>
	::sys <jsonencode #j (("a" 1) ("b" ("x" true)) ("f" 1.5) ("n" null))> <!>
	::sys <eq #j '{"a":1,"b":["x",true],"f":1.5,"n":null}'> <!>
	::sys <jsonencode #e ()> <!>
	::sys <eq #e "[]"> <!>
	::sys <json #v '{"s":"a\"b","t":[1,2]}'> <!>
	::sys <jsonencode #r #v> <!>
	::sys <eq #r '{"s":"a\"b","t":[1,2]}'> <!>
	::sys<writenl test42 jsonencode OK>;
<test42 jsonencode>
	::sys<writenl test42 jsonencode "*NG*">;

<test43 cookieparse>
	::sys <cookieparse #c "a=1; b=hello world; q=2; bad; =empty"> <!>
	::sys <eq #c (("a" "1") ("b" "hello world") ("q" "2"))> <!>
	::sys <writenl test43 cookieparse OK>;
<test43 cookieparse>
	::sys<writenl test43 cookieparse "*NG*">;

<test44 hmacsha256>
	::sys <hmacsha256 #h "The quick brown fox jumps over the lazy dog" "key"> <!>
	::sys <eq #h "f7bc83f430538424b13298e6aa6fb143ef4d59a14946175997479dbc2d1a3cd8"> <!>
	::sys <writenl test44 hmacsha256 OK>;
<test44 hmacsha256>
	::sys<writenl test44 hmacsha256 "*NG*">;

?<test1 append>
 <test2 append>
 <test3 reverse>
 <test4 reverse>
 <test5 comment>
 <test6 comment>
 <test7 args>
 <retract append>
 <test8 include>
 <test9 include>
 <erase append>
 <test10 include>
 <test11 include>
 <test12 module>
 <test13 obj>
 <test14 obj>
 <test15 token>
 <test16 char>
 <test17 compare>
 <test18 comparef>
 <test19 compare>
 <test20 comparef>
 <test21 compare>
 <test22 comparef>
 <test26 urlencode>
 <test27 http>
 <test28 http>
 <test29 http>
 <test30 http>
 <test31 http>
 <test32 json>
 <test33 jsonpath>
 <test34 json>
 <test35 json>
 <test36 json>
 <test37 json>
 <test38 jsonpath>
 <test39 urldecode>
 <test40 urldecode>
 <test41 htmlescape>
 <test42 jsonencode>
 <test43 cookieparse>
 <test44 hmacsha256>
;


// test unify test 23-24
?<load unify.pl>;

