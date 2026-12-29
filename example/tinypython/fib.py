
l = 0
m = 1

print 0, l
print 1, m

for i in range(10):
  n = l+m
  print i+2,n
  l = m
  m = n
