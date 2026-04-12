# Research Paper
* Name: Oksana Pooley
* Semester: Spring 2026
* Topic: Huffman Coding



Note the following is an example outline to help you. Please rework as you need, you do not need to follow the section heads and *YOU SHOULD NOT* make everything a bulleted list. This needs to read as an executive report/research paper. 

## Introduction
- What is the algorithm/datastructure?
- What is the problem it solves? 
- Provide a brief history of the algorithm/datastructure. (make sure to cite sources)
- Provide an introduction to the rest of the paper. 


## Analysis of Algorithm/Datastructure
Make sure to include the following:
- Time Complexity
- Space Complexity
- General analysis of the algorithm/datastructure
'header overhead affects compression ratios differently for smaller vs large files
## Empirical Analysis
- What is the empirical analysis?
- Provide specific examples / data.
Actual compression in this case, bitwise compression estimate (roughly/8), header overhead (how it affects smaller files, larger files)
Lorem ipsum texts [].
## Application
- What is the algorithm/datastructure used for?
- Provide specific examples
- Why is it useful / used in that field area?
- Make sure to provide sources for your information.


## Implementation
- What language did you use?
- What libraries did you use?
- What were the challenges you faced?
One thing became clear when I was deep into my code was that in order to achieve true compression, I would need to implement a bit buffer, bit reading and writing functions, tree serialization and deserialization, byte level file input and output, bitwise operators and many other functions and structures that are beyond the scope of my knowledge at this time. I wish I had realized this earlier in the project, and maybe simplified it to focus on the bit "wrangling" part with a lesser focus on the Huffman Algorithm part. That would, however, defeat the purpose of the assignemnt.
For the sake of the learning experience with the algorithm, we can say that we realize that because $0$ and $1$ are stored as characters in our files, our files are eight times bigger than they need to be. Each character is $1$ byte, which is $8$ bits, so instead of taking up $1$ bit, a $0$ or a $1$ in the output text file is taking up $8$ bits.
- Provide key points of the algorithm/datastructure implementation, discuss the code.
- If you found code in another language, and then implemented in your own language that is fine - but make sure to document that.
fileprocessor.c, encodeFile and decodeFile came out very long and I tried to break them up into smaller tasks, which seemed very logical at first. But once I attempted to make all the moving pieces work together, it did not. So I reverted to the bigger functions, which seemed counter intuitive, yet necessary for the process to work given how complex the process itself is.Things got confusing with freeing allocated memory and making sure that there are no memory leaks.

## Summary
- Provide a summary of your findings
- What did you learn?

## LLM Use Disclosure 
Testing, figuring out best structures, check if my assumptions are correct

## References

Lorem Ipsum. lipsum.com. Retrieved April 12, 2026 from https://www.lipsum.com/

