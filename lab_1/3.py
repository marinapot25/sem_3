import matplotlib.pyplot as plt
import pandas as pd

files = ["distributionDouble1D100.txt", "expectationDouble1D100.txt", "distributionDouble2D100.txt", "expectationDouble2D100.txt",]

def read_txt_files(file):
	table = pd.read_table(file, sep = " ", header = None, names = ['N', 'prob'])
	table['N'] = table['N'].astype(int)
	table['prob'] = table['prob'].astype(float)
	return table

distributionDouble1D100 = read_txt_files(files[0])
expectationDouble1D100 = read_txt_files(files[1])
distributionDouble2D100 = read_txt_files(files[2])
expectationDouble2D100 = read_txt_files(files[3])

plt.title('Double1 D100 distribution')
plt.bar(distributionDouble1D100['N'], distributionDouble1D100['prob'])
plt.tight_layout()
plt.savefig('Double1D100distribution.png')
plt.close()

plt.title('Double1 D100 expected value')
plt.scatter(expectationDouble1D100['N'], expectationDouble1D100['prob'], s=5)
plt.tight_layout()
plt.savefig('Double1D100expected.png')
plt.close()

plt.title('Double2 D100 distribution')
plt.bar(distributionDouble2D100['N'], distributionDouble2D100['prob'])
plt.tight_layout()
plt.savefig('Double2D100distribution.png')
plt.close()

plt.title('Double2 D100 expected value')
plt.scatter(expectationDouble2D100['N'], expectationDouble2D100['prob'], s=5)
plt.tight_layout()
plt.savefig('Double2D100expected.png')
plt.close()
