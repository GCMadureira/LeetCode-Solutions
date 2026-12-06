// why do they force us to use unsafe code
// 0ms

impl Solution {
    pub fn remove_duplicates(nums: &mut Vec<i32>) -> i32 {
        unsafe {
            let mut current_index = 1;
            let mut current_count = 1;
            for index in 1..nums.len() {
                let num = *nums.get_unchecked(index);
                if num != *nums.get_unchecked(index - 1) {
                    *nums.get_unchecked_mut(current_index) = num;
                    current_index += 1;
                    current_count = 1;
                } else if current_count < 2 {
                    *nums.get_unchecked_mut(current_index) = num;
                    current_index += 1;
                    current_count += 1;
                }
            }

            current_index as i32
        }
    }
}