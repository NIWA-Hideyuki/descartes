
l = 0
m = 1

print 0, " ", l, "\n"
print 1, " ", m, "\n"

i=0
10.times do
  n = l+m 
  print i+2," ", n, "\n"
  l = m
  m = n
  i = i + 1
end
