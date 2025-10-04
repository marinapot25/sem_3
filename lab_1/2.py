import matplotlib.pyplot as plt
import pandas as pd

files = ["distributionPenaltyD100.txt", "distributionBonusD100.txt", "distributionPenalty3D6.txt", "distributionBonus3D6.txt"]

def read_txt_files(file):
	table = pd.read_table(file, sep = " ", header = None, names = ['N', 'prob'])
	table['N'] = table['N'].astype(int)
	table['prob'] = table['prob'].astype(float)
	return table

distributionPenaltyD100 = read_txt_files(files[0])
distributionBonusD100 = read_txt_files(files[1])
distributionPenalty3D6 = read_txt_files(files[2])
distributionBonus3D6 = read_txt_files(files[3])

plt.title('Penalty D100')
plt.bar(distributionPenaltyD100['N'], distributionPenaltyD100['prob'])
plt.tight_layout()
plt.savefig('PenaltyD100.png')
plt.close()

plt.title('Bonus D100')
plt.bar(distributionBonusD100['N'], distributionBonusD100['prob'])
plt.tight_layout()
plt.savefig('BonusD100.png')
plt.close()

plt.title('Penalty 3D6')
plt.bar(distributionPenalty3D6['N'], distributionPenalty3D6['prob'])
plt.tight_layout()
plt.savefig('Penalty3D6.png')
plt.close()

plt.title('Bonus 3D6')
plt.bar(distributionBonus3D6['N'], distributionBonus3D6['prob'])
plt.tight_layout()
plt.savefig('Bonus3D6.png')
plt.close()
