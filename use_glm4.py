from zhipuai import ZhipuAI
import sys
if len(sys.argv)!=2:
    print("请输入一个问题")
    sys.exit()

Problem = sys.argv[1]

client = ZhipuAI(api_key="b07448e5bc775fd2cab7638f2e78938d.nkDIfmacMUuoPoja")
response = client.chat.completions.create(
model="glm-4-0520",
    messages=[
        {
            "role": "system",
            "content": "你是一个乐于解答各种问题的助手，你的任务是为用户提供专业、准确、有见地的建议。" 
        },
        {
            "role": "user",
            "content": Problem
        }
    ],
    top_p= 0.7,
    temperature= 0.95,
    max_tokens=200,
    tools = [{"type":"web_search","web_search":{"search_result":True}}],
#    stream=True,
)
#for trunk in response:
#    print(trunk)
print(response.choices[0].message)
#rint(response)