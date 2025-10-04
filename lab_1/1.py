import matplotlib.pyplot as plt
import pandas as pd

files = ["distributionD100.txt", "expectationD100.txt", "distribution3D6.txt", "expectation3D6.txt"]

def read_txt_files(file):
	table = pd.read_table(file, sep = " ", header = None, names = ['N', 'prob'])
	table['N'] = table['N'].astype(int)
	table['prob'] = table['prob'].astype(float)
	return table

distributionD100 = read_txt_files(files[0])
expectationD100 = read_txt_files(files[1])
distribution3D6 = read_txt_files(files[2])
expectation3D6 = read_txt_files(files[3])

plt.title('Distribution D100')
plt.bar(distributionD100['N'], distributionD100['prob'])
plt.tight_layout()
plt.savefig('DistributionD100.png')
plt.close()

plt.title('Expected value D100')
plt.scatter(expectationD100['N'], expectationD100['prob'], s=5)
plt.tight_layout()
plt.savefig('ExpectedD100.png')
plt.close()

plt.title('Distribution 3D6')
plt.bar(distribution3D6['N'], distribution3D6['prob'])
plt.tight_layout()
plt.savefig('Distribution3D6.png')
plt.close()

plt.title('Expected value 3D6')
plt.scatter(expectation3D6['N'], expectation3D6['prob'], s=5)
plt.tight_layout()
plt.savefig('Expected3D6.png')
plt.close()
