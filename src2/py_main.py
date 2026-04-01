import joblib
import sklearn
import os
import time

def func(filepath, filepath2):
	gbdt = joblib.load(filepath2)
	a = 0
	o = 0
	s = 0
	p = 0
	num = 0
	path = filepath
	f = open(path)
	silt = 0
	others = 0
	ps = 0
	algea = 0
	data = []
	su = int(f.readline())
	if su == 0:
		print("No data.")
		return
	for line in f:
		l = [float(x) for x in line.split(' ')]
		for i in range(1, 4):
			l[i] = l[i] / l[0]
		data.append(l)

	pred = gbdt.predict(data)
	for item in pred:
		if item == 1:
			algea += 1
		elif item == 4:
			ps += 1
		elif item == 2:
			others += 1
		else:
			silt += 1
	#print(f'藻类占比：{algea/su}\n微塑料占比：{ps/su}\n泥沙占比：{silt/su}\n其余占比：{others/su}\n\n')
	f.close()

	return algea, ps, silt, others, algea/su, ps/su, silt/su, others/su