"""
Python Object-Oriented Statistics Calculator
Demonstrates OOP principles with encapsulation and method design.
"""


class StatisticsCalculator:
    """
    A class to calculate basic statistics on a list of integers.
    Encapsulates data and provides methods for mean, median, and mode.
    """

    def __init__(self, data: list[int]):
        """Initialize with a list of integers."""
        if not data:
            raise ValueError("Data list cannot be empty.")
        self._data = list(data)  # encapsulate data as private attribute

    @property
    def data(self) -> list[int]:
        """Read-only access to the underlying data."""
        return list(self._data)

    def calculate_mean(self) -> float:
        """Return the arithmetic mean of the data."""
        return sum(self._data) / len(self._data)

    def calculate_median(self) -> float:
        """Return the median value of the data."""
        sorted_data = sorted(self._data)
        n = len(sorted_data)
        mid = n // 2
        if n % 2 == 1:
            return float(sorted_data[mid])
        else:
            return (sorted_data[mid - 1] + sorted_data[mid]) / 2.0

    def calculate_mode(self) -> dict:
        """
        Return all mode value(s) and their frequency.
        Returns a dict mapping value -> count for all modes.
        """
        freq = {}
        for val in self._data:
            freq[val] = freq.get(val, 0) + 1

        max_count = max(freq.values())
        modes = {k: v for k, v in freq.items() if v == max_count}
        return dict(sorted(modes.items()))

    def summary(self) -> str:
        """Return a formatted summary string of all statistics."""
        mean = self.calculate_mean()
        median = self.calculate_median()
        modes = self.calculate_mode()
        mode_str = ", ".join(f"{k} (count: {v})" for k, v in modes.items())
        return (
            f"=== Python OOP Statistics Calculator ===\n"
            f"Data:    {self._data}\n\n"
            f"Mean:    {mean:.2f}\n"
            f"Median:  {median:.2f}\n"
            f"Mode(s): {mode_str}"
        )


if __name__ == "__main__":
    data = [4, 1, 2, 2, 3, 5, 2, 4, 4, 1]
    calc = StatisticsCalculator(data)
    print(calc.summary())