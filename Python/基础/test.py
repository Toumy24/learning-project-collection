# class_static_methods.py
"""
类方法与静态方法
- 类方法(@classmethod)：操作类属性，第一个参数是cls
- 静态方法(@staticmethod)：与类相关但不需要类或实例参数
"""

class Family:
    family_name = "张"
    family_count = 0
    
    def __init__(self, name):
        self.name = name
        Family.family_count += 1
    
    # 实例方法
    def introduce(self):
        return f"你好，我是{self.name}，来自{Family.family_name}家"
    
    # 类方法
    @classmethod
    def create_family_member(cls, name):
        """创建新家庭成员并更新计数"""
        print(f"创建{cls.family_name}家的新成员")
        return cls(name)
    
    # 类方法也可以用于修改类状态
    @classmethod
    def change_family_name(cls, new_name):
        """更改整个家族的姓氏"""
        cls.family_name = new_name
        return f"家族姓氏已改为{new_name}"
    
    # 静态方法
    @staticmethod
    def family_motto():
        """与家族相关但不需要访问类或实例的方法"""
        return "团结就是力量"

if __name__ == "__main__":
    print("\n=== 类方法与静态方法 ===")
    
    # 使用类方法创建实例
    member1 = Family.create_family_member("张三")
    print(member1.introduce())  # 你好，我是张三，来自张家
    
    # 使用类方法修改类属性
    print(Family.change_family_name("王"))
    member2 = Family.create_family_member("王四")
    print(member2.introduce())  # 你好，我是王四，来自王家
    
    # 静态方法使用
    print(Family.family_motto())  # 团结就是力量
    
    # 通过实例访问类方法和静态方法
    print(member1.family_motto())  # 团结就是力量
    print(member2.change_family_name("李"))  # 家族姓氏已改为李
    
    # 查看所有实例共享的类属性
    print(f"家庭成员总数: {Family.family_count}")  # 2