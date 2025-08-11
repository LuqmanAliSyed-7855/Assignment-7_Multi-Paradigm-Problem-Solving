from typing import List, Union   # Import typing hints for clarity

class StatisticsCalculator:
    def __init__(self, numbers: List[int]):
        # Store the original list of integers
        self.numbers = numbers

    def mean(self) -> float:
        # Compute sum of all numbers
        total = sum(self.numbers)
        # Divide by count to get average
        return total / len(self.numbers)

    def median(self) -> float:
        # Sort a copy to avoid mutating original data
        data = sorted(self.numbers)
        # Compute length once
        n = len(data)
        # If even count, average the two middle values
        if n % 2 == 0:
            left = data[n // 2 - 1]         # Left middle
            right = data[n // 2]            # Right middle
            return (left + right) / 2.0     # Average as float
        # If odd count, return the middle element
        return float(data[n // 2])

    def mode(self) -> List[int]:
        # Dictionary to count frequency of each number
        freq = {}
        # Count occurrences
        for x in self.numbers:
            freq[x] = freq.get(x, 0) + 1
        # Find the maximum frequency
        max_count = max(freq.values())
        # Return all numbers whose frequency equals the maximum (supports multimodal)
        return [k for k, v in freq.items() if v == max_count]

if __name__ == "__main__":
    # Example usage with a sample dataset
    data = [4, 2, 5, 2, 3, 2, 8, 5, 5]
    # Create calculator instance
    stats = StatisticsCalculator(data)
    # Compute and print mean
    print(f"Mean: {stats.mean():.2f}")
    # Compute and print median
    print(f"Median: {stats.median():.2f}")
    # Compute and print list of modes
    print(f"Mode(s): {stats.mode()}")
