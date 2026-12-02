# class Solution:
#     def search(self, nums: List[int], target: int) -> int:
#         l = 0
#         r = len(nums) - 1
    
#         while l < r:
#             m = l + (r - l) // 2  
    
#             if nums[m] > nums[r]:
#                 l = m + 1
#             else:
#                 r = m
        
#         nums = nums[l:-1] + nums[0: l]


#         l = 0
#         r = len(nums) - 1
#         while (l < r): 
#             m = l + (r - l) // 2

#             if target >= nums[m]:
#                 l = m
#             else:
#                 r = m - 1
        
#         return m