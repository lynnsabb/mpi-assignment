# Performance Graph Generator for MPI Mandelbrot Assignment
# Generates speedup and efficiency comparison graphs

import matplotlib.pyplot as plt
import numpy as np

# Performance data from experimental results
processes = [2, 4, 8]
static_speedup = [2.18, 1.68, 2.40]
dynamic_speedup = [1.06, 2.34, 3.40]
static_efficiency = [109.0, 42.0, 30.0]
dynamic_efficiency = [53.0, 58.5, 42.5]

# Try to use seaborn style if available
try:
    plt.style.use('seaborn-v0_8-darkgrid')
except:
    try:
        plt.style.use('seaborn-darkgrid')
    except:
        pass

plt.rcParams['figure.dpi'] = 100
plt.rcParams['savefig.dpi'] = 300

# ============================================
# Graph 1: Speedup vs Number of Processes
# ============================================
plt.figure(figsize=(10, 6))

# Plot lines
plt.plot(processes, static_speedup, 'o-', color='#2E86AB', label='Static Scheduling', 
         linewidth=2.5, markersize=10, markerfacecolor='white', markeredgewidth=2)
plt.plot(processes, dynamic_speedup, 's-', color='#A23B72', label='Dynamic Scheduling', 
         linewidth=2.5, markersize=10, markerfacecolor='white', markeredgewidth=2)

# Baseline line
plt.axhline(y=1.0, color='red', linestyle='--', linewidth=1.5, label='Sequential (baseline)', alpha=0.7)

# Add value labels on points
for i, (p, s_val, d_val) in enumerate(zip(processes, static_speedup, dynamic_speedup)):
    plt.annotate(f'{s_val:.2f}x', (p, s_val), textcoords="offset points", 
                 xytext=(0,10), ha='center', fontsize=9, color='#2E86AB', fontweight='bold')
    plt.annotate(f'{d_val:.2f}x', (p, d_val), textcoords="offset points", 
                 xytext=(0,10), ha='center', fontsize=9, color='#A23B72', fontweight='bold')

# Labels and title
plt.xlabel('Number of Processes', fontsize=13, fontweight='bold')
plt.ylabel('Speedup', fontsize=13, fontweight='bold')
plt.title('Speedup vs Number of Processes', fontsize=15, fontweight='bold', pad=15)

# Legend and grid
plt.legend(fontsize=11, loc='best', framealpha=0.9)
plt.grid(True, alpha=0.3, linestyle='-', linewidth=0.5)
plt.xticks(processes, fontsize=11)
plt.yticks(fontsize=11)

# Set y-axis to start from 0
plt.ylim(bottom=0, top=max(max(static_speedup), max(dynamic_speedup)) * 1.2)

plt.tight_layout()
plt.savefig('speedup_graph.png', dpi=300, bbox_inches='tight')
print("Saved: speedup_graph.png")

# ============================================
# Graph 2: Efficiency vs Number of Processes
# ============================================
plt.figure(figsize=(10, 6))

# Plot lines
plt.plot(processes, static_efficiency, 'o-', color='#2E86AB', label='Static Scheduling', 
         linewidth=2.5, markersize=10, markerfacecolor='white', markeredgewidth=2)
plt.plot(processes, dynamic_efficiency, 's-', color='#A23B72', label='Dynamic Scheduling', 
         linewidth=2.5, markersize=10, markerfacecolor='white', markeredgewidth=2)

# Ideal efficiency line
plt.axhline(y=100, color='red', linestyle='--', linewidth=1.5, label='Ideal (100%)', alpha=0.5)

# Add value labels on points
for i, (p, s_val, d_val) in enumerate(zip(processes, static_efficiency, dynamic_efficiency)):
    plt.annotate(f'{s_val:.1f}%', (p, s_val), textcoords="offset points", 
                 xytext=(0,10), ha='center', fontsize=9, color='#2E86AB', fontweight='bold')
    plt.annotate(f'{d_val:.1f}%', (p, d_val), textcoords="offset points", 
                 xytext=(0,10), ha='center', fontsize=9, color='#A23B72', fontweight='bold')

# Labels and title
plt.xlabel('Number of Processes', fontsize=13, fontweight='bold')
plt.ylabel('Efficiency (%)', fontsize=13, fontweight='bold')
plt.title('Efficiency vs Number of Processes', fontsize=15, fontweight='bold', pad=15)

# Legend and grid
plt.legend(fontsize=11, loc='best', framealpha=0.9)
plt.grid(True, alpha=0.3, linestyle='-', linewidth=0.5)
plt.xticks(processes, fontsize=11)
plt.yticks(fontsize=11)

# Set y-axis to start from 0
plt.ylim(bottom=0, top=max(max(static_efficiency), max(dynamic_efficiency)) * 1.2)

plt.tight_layout()
plt.savefig('efficiency_graph.png', dpi=300, bbox_inches='tight')
print("Saved: efficiency_graph.png")

print("\nGraphs created successfully!")
print("Files: speedup_graph.png, efficiency_graph.png")

