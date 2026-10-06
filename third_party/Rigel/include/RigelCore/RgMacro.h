#ifndef __RG_COMMON_MACRO__
#define __RG_COMMON_MACRO__


#define rgPointerDeclaration(class_name)								\
	class class_name;													\
	using class_name##Ptr		= std::shared_ptr<class_name>;			\
	using class_name##ConstPtr	= std::shared_ptr<const class_name>;	\
	using class_name##WeakPtr	= std::weak_ptr<class_name>;			\
	using class_name##ConstWeakPtr = std::weak_ptr<const class_name>;

#define rgNewMacro(className)											\
	static std::shared_ptr<className> New()		{return std::shared_ptr<className>(new className);}


#define rgNewVariadicMacro(className)									\
	template<typename... Args>											\
	static std::shared_ptr<className> New(Args&&... args) { return std::shared_ptr<className>(new className(std::forward<Args>(args)...)); }


#define rgClassNameMacro(thisClass)										\
	__declspec(property(get = getClassName)) rg::String	ClassName;		\
	virtual rg::String getClassName() const {	return L#thisClass;	}	\
	static  rg::String getStaticClassName() {	return L#thisClass; }	


#define rgParameterDeclarationMacro(Type, ParamName)											\
    __declspec(property(get = get##ParamName, put = set##ParamName)) const Type& ParamName;	\
	const Type& get##ParamName() const;														\
	void set##ParamName(const Type& val);
    

#define rgParameterDefinitionMacro(ClassName, Type, ParamName, Member)					\
	const Type& ClassName##::get##ParamName##() const { return Member; }			\
	void ClassName##::set##ParamName##(const Type& val) { Member = val; }

#endif