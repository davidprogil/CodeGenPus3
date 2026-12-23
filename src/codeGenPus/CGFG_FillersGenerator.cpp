/*****************************************************************************/
/* Copyright Tawazun 2023 */
/* Project: Interface Tool */
/* Author: David Gil */
/*****************************************************************************/

/* System Includes ***********************************************************/
#include <iostream>
#include <algorithm>



/* Application Includes ******************************************************/
#include "CGFG_FillersGenerator.h"

void GenerateFieldDeclaration(FILE *fh,CGDM_Field *field,std::vector <CGDM_Field>  *fields,CGDM_Interface *interface);
void WriteFunctionSignature(FILE *fh,CGDM_Packet *packet,CGDM_Interface *interface);
void WriteSizersSignature(FILE *fh,CGDM_Interface *interface,bool isPrototype);

/* Public Methods  ***********************************************************/
CGFG_FillersGenerator::CGFG_FillersGenerator(FILE *fhHeader_p,FILE *fhSource_p,std::string preffix_p)
{ // Constructor
	this->fhHeader=fhHeader_p;
	this->fhSource=fhSource_p;
	this->preffix=preffix_p;
}

void CGFG_FillersGenerator::GenerateHeader(CGDM_Interface *interface)
{
	printf("\tcopyright...\n");
	interface->preffix=this->preffix;
	fprintfCopyright(this->fhHeader);
	fprintf(this->fhHeader,"\n");
	fprintf(this->fhHeader,"#ifndef %sF_Fillers_H\n",this->preffix.c_str());
	fprintf(this->fhHeader,"#define %sF_Fillers_H\n",this->preffix.c_str());
	fprintf(this->fhHeader,"\n");

	fprintfLabel(this->fhHeader,"system includes");
	fprintf(this->fhHeader,"/* none */");
	fprintf(this->fhHeader,"\n");

	fprintfLabel(this->fhHeader,"application includes");
	fprintf(this->fhHeader,"#include <myTypes.h>");
	fprintf(this->fhHeader,"\n");

	fprintfLabel(this->fhHeader,"component includes");
	fprintf(this->fhHeader,"#include <%s_FillersUser.h>\n",this->preffix.c_str());
	fprintf(this->fhHeader,"\n");

	fprintfLabel(this->fhHeader,"macros");

	// packet IDS /////////////////////////////////////////////////////////////////////////
	printf("\tpacket IDs...\n");
	fprintf(this->fhHeader,"//packet IDs\n");

	for (auto & thisPacket : interface->packets)
	{
		fprintf(this->fhHeader,"#define %s_%s_PACKETID (%s)\n",this->preffix.c_str(),stringToUpperString(thisPacket.name).c_str(),thisPacket.id.c_str());
		fprintf(this->fhHeader,"#define %s_%s_SERVICE ((%s_%s_PACKETID & (0xFF00)) >> 8)\n",this->preffix.c_str(),stringToUpperString(thisPacket.name).c_str(),this->preffix.c_str(),stringToUpperString(thisPacket.name).c_str());
		fprintf(this->fhHeader,"#define %s_%s_SUBSERVICE (%s_%s_PACKETID & (0x00FF))\n",this->preffix.c_str(),stringToUpperString(thisPacket.name).c_str(),this->preffix.c_str(),stringToUpperString(thisPacket.name).c_str());


	}
	fprintf(this->fhHeader,"\n");

	fprintfLabel(this->fhHeader,"types");
	// enums /////////////////////////////////////////////////////////////////////////
	printf("\tEnumerations...\n");
	fprintf(this->fhHeader,"//enumerations\n");
	for (auto & thisEnum : interface->typeEnums)
	{
		//typedef enum _ASW_EnumPktType_t
		fprintf(this->fhHeader,"typedef enum _%s_%s_t\n",this->preffix.c_str(),thisEnum.name.c_str());
		fprintf(this->fhHeader,"{\n");
		int elementsNo=0;

		for (auto & thisEnumElement : thisEnum.elements)
		{
			fprintf(this->fhHeader,"  %s_%s=%d,\n",this->preffix.c_str(),thisEnumElement.label.c_str(),thisEnumElement.value);
			elementsNo++;
		}
		std::string label=thisEnum.elements.at(0).label;
		std::string abbrev2=label.substr(0,label.find('_'));
		fprintf(this->fhHeader,"  %s_%s_NB=%d\n",preffix.c_str(),abbrev2.c_str(),elementsNo);

		fprintf(this->fhHeader,"} %s_%s_t;\n",this->preffix.c_str(),thisEnum.name.c_str());
		fprintf(this->fhHeader,"\n");
	}
	fprintf(this->fhHeader,"\n");
	// structures /////////////////////////////////////////////////////////////////////////
	printf("\tStructures...\n");
	fprintf(this->fhHeader,"//structures\n");
	for (auto & thisStruct : interface->typeStructures)
	{
		//typedef struct __attribute__((packed)) _ASW_UnexpectedValueUint16_t_ //TODO
		fprintf(this->fhHeader,"typedef struct __attribute__((packed)) _%s_%s_t_\n",this->preffix.c_str(),thisStruct.name.c_str());
		fprintf(this->fhHeader,"{\n");
		for (auto & thisField : thisStruct.fields)
		{
			GenerateFieldDeclaration(this->fhHeader,&thisField,&thisStruct.fields,interface);
		}
		fprintf(this->fhHeader,"} %s_%s_t;\n",this->preffix.c_str(),thisStruct.name.c_str());
		fprintf(this->fhHeader,"\n");
	}
	fprintf(this->fhHeader,"\n");
	// packets /////////////////////////////////////////////////////////////////////////
	printf("\tPackets...\n");
	fprintf(this->fhHeader,"//packets\n");
	for (auto & thisPacket : interface->packets)
	{
		fprintf(this->fhHeader,"typedef struct __attribute__((packed)) _%s_%s_t_\n",this->preffix.c_str(),thisPacket.name.c_str());
		fprintf(this->fhHeader,"{\n");
		for (auto & thisField : thisPacket.fields)
		{
			GenerateFieldDeclaration(this->fhHeader,&thisField,&thisPacket.fields,interface);
		}
		fprintf(this->fhHeader,"} %s_%s_t;\n",this->preffix.c_str(),thisPacket.name.c_str());
		fprintf(this->fhHeader,"\n");
	}
	fprintf(this->fhHeader,"\n");
	// prototypes /////////////////////////////////////////////////////////////////////////
	printf("\tPrototypes...\n");
	//packets
	for (auto & thisPacket : interface->packets)
	{
		WriteFunctionSignature(this->fhHeader,&thisPacket,interface);
		fprintf(this->fhHeader,";\n");
	}
	fprintf(this->fhHeader,"\n");
	//sizers
	WriteSizersSignature(this->fhHeader,interface,true);
	fprintf(this->fhHeader,"\n");
	//end if
	fprintf(this->fhHeader,"#endif\n");
}

void CGFG_FillersGenerator::GenerateSource(CGDM_Interface *interface)
{
	printf("\tcopyright...\n");
	interface->preffix=this->preffix;
	fprintfCopyright(this->fhSource);
	fprintf(this->fhSource,"\n");
	fprintfSystemIncldudes(this->fhSource);
	fprintf(this->fhSource,"\n");
	fprintfLabel(this->fhSource,"component includes");
	fprintf(this->fhSource,"#include <%s_FillersUser.h>\n",interface->preffix.c_str());
	fprintf(this->fhSource,"#include <%s_Fillers.h>\n",interface->preffix.c_str());
	fprintf(this->fhSource,"\n");
	fprintfLabel(this->fhSource,"local macros");
	fprintf(this->fhSource,"/* none */\n");
	fprintf(this->fhSource,"\n");
	fprintfLabel(this->fhSource,"local types");
	fprintf(this->fhSource,"/* none */\n");
	fprintf(this->fhSource,"\n");
	fprintfLabel(this->fhSource,"public variables");
	fprintf(this->fhSource,"/* none */\n");
	fprintf(this->fhSource,"\n");
	fprintfLabel(this->fhSource,"local variables");
	fprintf(this->fhSource,"/* none */\n");
	fprintf(this->fhSource,"\n");
	fprintfLabel(this->fhSource,"local prototypes");
	fprintf(this->fhSource,"/* none */\n");
	fprintf(this->fhSource,"\n");
	fprintfLabel(this->fhSource,"public functions");
	//fillers
	printf("\tfillers structures...\n");
	//TODO
	printf("\tfillers packets... %ld\n",interface->packets.size());
	//WriteFunctionSignature(FILE *fh,CGDM_Packet *packet,CGDM_Interface *interface)
	for (auto & thisPacket : interface->packets)
	{
		WriteFunctionSignature(this->fhSource,&thisPacket,interface);
		fprintf(this->fhSource,"\n");
		fprintf(this->fhSource,"{\n");
		for (auto & thisField : thisPacket.fields)
		{
			if (((thisField.isStructure)&&(thisField.isUserCode))&&(thisField.type!="variable"))
			{
				fprintf(this->fhSource,"  memcpy(&target->%s, %s, sizeof(%s_t));\n",thisField.name.c_str(),thisField.name.c_str(),thisField.type.c_str());
			}
			else if (((thisField.isStructure)&&(thisField.isUserCode==false))&&(thisField.type!="variable"))
			{
				fprintf(this->fhSource,"  memcpy(&target->%s, %s, sizeof(%s_%s_t));\n",thisField.name.c_str(),thisField.name.c_str(),interface->preffix.c_str(),thisField.type.c_str());
			}
			else if (thisField.hasMultiplicity)
			{
				fprintf(this->fhSource,"  if (%s != NULL && %s > 0) {\n",thisField.name.c_str(),thisField.multiplicityFromField.c_str());
				fprintf(this->fhSource,"    memcpy(&target->%s, %s, sizeof(uint8_t) * %s);\n",thisField.name.c_str(),thisField.name.c_str(),thisField.multiplicityFromField.c_str());
				fprintf(this->fhSource,"  }\n");
			}
			else if (thisField.type!="variable")//native or enum
			{
				fprintf(this->fhSource,"  target->%s = %s;\n",thisField.name.c_str(),thisField.name.c_str());
			}
			if (thisField.type=="variable")
			{
				fprintf(this->fhSource,"  if (%s != NULL && %sNb > 0) {\n",thisField.name.c_str(),thisField.name.c_str());
				fprintf(this->fhSource,"    memcpy(&target->%s, %s, %sNb);\n",thisField.name.c_str(),thisField.name.c_str(),thisField.name.c_str());
				fprintf(this->fhSource,"  }\n");

			}

		}
		fprintf(this->fhSource,"}\n");
		fprintf(this->fhSource,"\n");
	}
	//sizers
	printf("\tsizers...\n");
	WriteSizersSignature(this->fhSource,interface,false);
}
/* Public Functions ******************************************************/
std::string stringToUpperString(std::string input_text)
{

	std::string out=input_text;
	std::transform(out.begin(), out.end(), out.begin(), ::toupper);

	return out;
}
void fprintfLabel(FILE *fh,std::string label)
{
	fprintf(fh,"/* %s-------------------------------------------------------------*/\n",label.c_str());
}
void fprintfCopyright(FILE *fh)
{
	fprintf(fh,"/*******************************************************************************/\n");
	fprintf(fh,"/* Copyright XXXXXXXXX 1998-YYYY                                               */\n");
	fprintf(fh,"/*                                                                             */\n");
	fprintf(fh,"/* xxxxxxxx@xxxxx.xxx                                                          */\n");
	fprintf(fh,"/*******************************************************************************/\n");
}

void fprintfSystemIncldudes(FILE *fh)
{
	fprintfLabel(fh,"system includes");
	fprintf(fh,"#include <stdlib.h>\n");
	fprintf(fh,"#include <stdio.h>\n");
	fprintf(fh,"#include <string.h>\n");
}


CGDM_TypeEnum *getEnumByName(std::string name,CGDM_Interface *interface)
{
	CGDM_TypeEnum *returnEnum=NULL;

	for (auto & thisEnum : interface->typeEnums)
	{
		if (thisEnum.name==name)
		{
			returnEnum=&thisEnum;
			break;
		}
	}

	return returnEnum;
}

CGDM_Field *getFieldFromName(std::string name,std::vector <CGDM_Field>  *brotherFields)
{
	CGDM_Field *returnField=NULL;
	for (auto & thisField : *brotherFields)
	{
		if (thisField.name==name)
		{
			returnField=&thisField;
			break;
		}
	}

	return returnField;
}
/* Private Methods  ***********************************************************/
void WriteSizersSignature(FILE *fh,CGDM_Interface *interface,bool isPrototype)
{


	for (auto & thisEnum : interface->typeEnums)
	{
		//TODO if it has any related type
		//uint16_t ASWF_GetSizeForEnumFid(ASW_EnumFid_t valueEnumFid);
		fprintf(fh,"uint16_t %sF_GetSizeFor%s(%s_%s_t value%s)",interface->preffix.c_str(),thisEnum.name.c_str(),interface->preffix.c_str(),thisEnum.name.c_str(),thisEnum.name.c_str());

		if (isPrototype)
		{
			fprintf(fh,";\n");
		}
		else
		{
			fprintf(fh,"\n");
			fprintf(fh,"{\n");
			fprintf(fh,"  uint16_t size = 0;\n");
			fprintf(fh,"  switch (value%s)\n",thisEnum.name.c_str());
			fprintf(fh,"  {\n");
			for (auto & thisEnumElement : thisEnum.elements)
			{
				if (thisEnumElement.relatedType!="null")
				{
					fprintf(fh,"    case %s_%s:\n",interface->preffix.c_str(),thisEnumElement.label.c_str());
					fprintf(fh,"      size = sizeof(%s_%s_t);\n",interface->preffix.c_str(),thisEnumElement.relatedType.c_str());
					fprintf(fh,"      break;\n");
				}
			}
			fprintf(fh,"    default:\n");
			fprintf(fh,"      size = 0;\n");
			fprintf(fh,"      break;\n");
			fprintf(fh,"  }\n");
			fprintf(fh,"  return size;\n");
			fprintf(fh,"}\n");
			fprintf(fh,"\n");
		}
	}
}

void WriteFunctionSignature(FILE *fh,CGDM_Packet *packet,CGDM_Interface *interface)
{
	fprintf(fh,"void %sF_Fill%s(%s_%s_t *target",interface->preffix.c_str(),packet->name.c_str(),interface->preffix.c_str(),packet->name.c_str());
	for (auto & thisField : packet->fields)
	{
		//type
		if (thisField.type=="variable")
		{
			fprintf(fh,", void ");
		}
		else if (thisField.isNative==false)
		{
			if (thisField.isUserCode==true)
			{
				fprintf(fh,", %s_t ",thisField.type.c_str());
			}
			else
			{
				fprintf(fh,", %s_%s_t ",interface->preffix.c_str(),thisField.type.c_str());
			}
		}
		else
		{
			fprintf(fh,", %s_t ",thisField.type.c_str());
		}

		//pointer
		if ((thisField.type=="variable")||(thisField.hasMultiplicity)||(thisField.isStructure)||(thisField.isUserCode))
		{
			fprintf(fh,"*");
		}
		//name
		fprintf(fh,"%s",thisField.name.c_str());
		//after
		if (thisField.type=="variable")
		{
			fprintf(fh,", uint16_t %sNb",thisField.name.c_str());
		}
	}


	fprintf(fh,")");
}
void GenerateFieldDeclaration(FILE *fh,CGDM_Field *thisField,std::vector <CGDM_Field>  *fields,CGDM_Interface *interface)
{
	if (thisField->type!="variable")
	{
		if (thisField->isEnum==false)
		{
			if (thisField->isNative==true)
			{
				fprintf(fh,"  %s_t ",thisField->type.c_str());
			}
			else
			{
				if (thisField->isUserCode==true)
				{
					fprintf(fh,"  %s_t ",thisField->type.c_str());
				}
				else
				{
					fprintf(fh,"  %s_%s_t ",interface->preffix.c_str(),thisField->type.c_str());
				}
			}
		}
		else
		{
			fprintf(fh,"  %s_t ",thisField->enumBaseType.c_str());
		}
	}
	else
	{
		fprintf(fh,"  union\n");
		fprintf(fh,"  {\n");
		//search field in types
		std::string relatedType="";
		for (auto & thisField2 : *fields)
		{
			if (thisField2.name==thisField->typeFromField)
			{
				relatedType=thisField2.type;
			}
		}
		//search enums in interface
		for (auto & thisEnum : interface->typeEnums)
		{
			if (thisEnum.name==relatedType)
			{
				//go into all enumElements
				std::vector <std::string> types;
				for (auto & thisEnumElement : thisEnum.elements)
				{
					if (thisEnumElement.relatedType!="null")
					{
						bool isFound=false;

						for (auto & thisString : types)
						{
							if (thisString==thisEnumElement.relatedType) isFound=true;
						}
						//if not repeated
						if (isFound==false)
						{
							types.push_back(thisEnumElement.relatedType);
							fprintf(fh,"   %s_%s_t %s;\n",interface->preffix.c_str(),thisEnumElement.relatedType.c_str(),thisEnumElement.relatedType.c_str());
						}
					}
				}
			}
		}
		fprintf(fh,"  }");
	}

	fprintf(fh,"%s",thisField->name.c_str());

	if (thisField->hasMultiplicity==true) //need to find max value
	{
		uint32_t maxValue=0;

		//find field with name
		for (auto & thisField2 : *fields)
		{
			if (thisField2.name==thisField->multiplicityFromField)
			{
				maxValue=std::stoi(thisField2.restrictionMaxInclusive);
			}
		}

		fprintf(fh,"[%d]",maxValue);
	}
	fprintf(fh,";\n");
}

/* Private Functions ******************************************************/
/* none */
