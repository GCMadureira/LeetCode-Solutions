// same solution as in problem 33, this time implemented in rust
// 0ms

impl Solution {
    fn binary_search(nums: &Vec<i32>, mut low: i32, mut high: i32, target: i32) -> bool {
        unsafe {
            while high >= low {
                let mid = (high - low)/2 + low;
                let mid_num = *nums.get_unchecked(mid as usize);
                if mid_num == target {
                    return true;
                } else if mid_num > target {
                    high = mid - 1;
                } else {
                    low = mid + 1;
                }
            }

            false
        }
    }

    pub fn search(nums: Vec<i32>, target: i32) -> bool {
        unsafe {
            let mut k = 0;
            for i in 1..nums.len() {
                if nums.get_unchecked(i) < nums.get_unchecked(i - 1) {
                    k = i;
                    break;
                }
            }

            Self::binary_search(&nums, k as i32, nums.len() as i32 - 1, target) || Self::binary_search(&nums, 0, k as i32 - 1, target)
        }
    }
}