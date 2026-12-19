// Time Complexity: O(log(m*n)) | Space Complexity: O(1)
bool searchMatrix(vector<vector<int>>& matrix, int target) {
    int m=matrix.size(), n=matrix[0].size();
    int i=0, j=m*n-1;
    while(i <= j){
        int mid = i+(j-i)/2;
        int midVal = matrix[mid/n][mid%n];
        if(midVal == target) return true;
        else if(midVal > target) j=mid-1;
        else i=mid+1;
    }
    return false;
}