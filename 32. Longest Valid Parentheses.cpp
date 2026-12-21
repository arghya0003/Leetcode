class Solution {
public:
    int longestValidParentheses(string s) {
        stack<int> st;
        st.push(-1);

        int n = s.length();

        int ans = 0 ;

        for(int i=0;i<n;i++){
            if (s[i] == '('){
                st.push(i);
            }
            else{
                st.pop();

                if (st.empty()){
                    st.push(i);
                }
                else{
                    ans = max(ans,i - st.top());
                }
            }
        }

        return ans;
    }
};

/*
we used stack to store the index of s[i] == '('
when stack is empty we push i
else take the maximum of ans and i - st.top() => i is curent idx ans st.top() is idx if the last valid parentheses

len = i - st.top()
*/