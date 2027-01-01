/* @unit 0C076F70-0C077314 +r13 -align16 -round=zero -macsave=1 +inc=src/gibletto +abs=_nlMatrixStack=0C2B067C,_nlMultiMatrix8=0C076EB0,_nlMultiMatrixRevOrder=0C076F30,_nlInnerProduct=0C077AD0,_nlMultiMatrix=0C076E50,_nlTranslateV=0C0779F0,_nlUnitMatrix=0C077A10 */
/* From gibletto's Dead or Alive 2 decomp, src/lib/libnaomi/nlxmtr.c (revision 3e50990). Copyright its contributors, GNU AGPL-3.0:
   see LICENSE and ORIGIN.md in this folder. Changed for this game 2027-01-01: only the part from nlMultiPushedMatrix to
   nlPushUnitMatrix, with the types it needs.
   ASM: dec_matrix and the two after it are inline assembly in that source too. */
#include "types.h"

typedef struct { Float x, y, z; } NLVECTOR3;
typedef struct { NLVECTOR3 pos, n; } NLPLANE;
typedef union { Float m[4][4]; Float v[16]; } NLMATRIX;
typedef struct { Sint16 num, max; NLMATRIX *base, *matrix; } NLMATRIXENTRY;
#define MODE_CURRENT	0
#define MODE_VIEW	2
extern NLMATRIXENTRY nlMatrixStack[];
extern void nlMultiMatrix8( NLMATRIX *m );
extern void nlMultiMatrixRevOrder( NLMATRIX *m );
extern void nlMultiMatrix( NLMATRIX *m );
extern NLMATRIX *nlPushMatrix( NLMATRIX *m );
extern Float nlInnerProduct( NLVECTOR3 *a, NLVECTOR3 *b );
extern void nlTranslateV( NLVECTOR3 *v );
extern void nlUnitMatrix( void );

void nlMultiPushedMatrix( void )
{
	nlMultiMatrix8( nlMatrixStack[MODE_CURRENT].matrix - 1 );
}

void nlMultiViewMatrix( void )
{
	nlMultiMatrixRevOrder( nlMatrixStack[MODE_VIEW].matrix );
}

void nlPushMultiViewMatrix( void )
{
	nlPushMatrix( nlMatrixStack[MODE_VIEW].matrix );
	nlMultiPushedMatrix();
}

NLMATRIX *nlPushViewMatrix( void )
{
	return nlPushMatrix( nlMatrixStack[MODE_VIEW].matrix );
}

/* flattens on a plane along its normal */
void nlParallelProj( NLPLANE *plane )
{
	NLMATRIX	m;
	Float	d;

	m.v[0] = 1.0f - plane->n.x * plane->n.x;
	m.v[5] = 1.0f - plane->n.y * plane->n.y;
	m.v[10] = 1.0f - plane->n.z * plane->n.z;
	m.v[1] = m.v[4] = -( plane->n.x * plane->n.y );
	m.v[2] = m.v[8] = -( plane->n.x * plane->n.z );
	m.v[6] = m.v[9] = -( plane->n.y * plane->n.z );
	d = nlInnerProduct( &plane->pos, &plane->n );
	m.v[12] = d * plane->n.x;
	m.v[13] = d * plane->n.y;
	m.v[14] = d * plane->n.z;
	m.v[3] = 0.0f;
	m.v[7] = 0.0f;
	m.v[11] = 0.0f;
	m.v[15] = 1.0f;
	nlMultiMatrix( &m );
}

/* flattens on a plane along the line from one point to another */
void nlPerspectiveProj( NLPLANE *plane, NLVECTOR3 *from, NLVECTOR3 *to )
{
	NLMATRIX	m;
	NLVECTOR3	v;
	Float	t, n;

	v.x = to->x - from->x;
	v.y = to->y - from->y;
	v.z = to->z - from->z;
	t = 1.0f / ( plane->n.x * v.x + plane->n.y * v.y + plane->n.z * v.z );
	n = plane->n.x * t;
	m.v[0] = 1.0f - v.x * n;
	m.v[1] = -( v.y * n );
	m.v[2] = -( v.z * n );
	n = plane->n.y * t;
	m.v[4] = -( v.x * n );
	m.v[5] = 1.0f - v.y * n;
	m.v[6] = -( v.z * n );
	n = plane->n.z * t;
	m.v[8] = -( v.x * n );
	m.v[9] = -( v.y * n );
	m.v[10] = 1.0f - v.z * n;
	n = nlInnerProduct( &plane->pos, &plane->n ) * t;
	m.v[12] = v.x * n;
	m.v[13] = v.y * n;
	m.v[14] = v.z * n;
	m.v[3] = 0.0f;
	m.v[7] = 0.0f;
	m.v[11] = 0.0f;
	m.v[15] = 1.0f;
	nlMultiMatrix( &m );
	nlTranslateV( from );
}

/* drops num matrices off the stack (at least one); the current one stays */
#pragma inline_asm(dec_matrix)
static Sint32 dec_matrix( Sint32 num, NLMATRIXENTRY *stack )
{
	CMP/PL	R4
	MOV.W	@R5+,R6
	BT	?L1
	MOV	#1,R4
?L1:
	MOV.W	@R5,R2
	ADD	#-2,R5
	CMP/GE	R4,R6
	SUB	R4,R6
	BT	?L2
	MOV	#0,R6
?L2:
	MOVT	R0
	MOV.L	@(4,R5),R7
	MOV	R6,R4
	SHLL8	R4
	CMP/GE	R2,R6
	SHLR2	R4
	MOV.W	R6,@R5
	ADD	R4,R7
	BT	?L3
	MOV.L	R7,@(8,R5)
?L3:
}

Sint32 nlDecMatrixPtr( Sint32 num )
{
	return dec_matrix( num, nlMatrixStack );
}

/* the same, and the last one dropped becomes the current one */
#pragma inline_asm(nlPopMatrix_asm)
static Sint32 nlPopMatrix_asm( Sint32 num )
{
	MOV.L	?POOL,R3
	CMP/PL	R4
	BT	?L1
	MOV	#1,R4
?L1:
	MOV.W	@R3+,R6
	FSCHG
	MOV.W	@R3,R2
	ADD	#-2,R3
	CMP/GE	R4,R6
	SUB	R4,R6
	BT	?L2
	MOV	#0,R6
?L2:
	MOVT	R0
	MOV.L	@(4,R3),R7
	MOV	R6,R4
	SHLL8	R4
	CMP/GE	R2,R6
	SHLR2	R4
	MOV.W	R6,@R3
	ADD	R4,R7
	BT	?L3
	MOV.L	R7,@(8,R3)
?L3:
	FMOV	@R7+,XD0
	FMOV	@R7+,XD2
	FMOV	@R7+,XD4
	FMOV	@R7+,XD6
	FMOV	@R7+,XD8
	FMOV	@R7+,XD10
	FMOV	@R7+,XD12
	FMOV	@R7+,XD14
	RTS
	FSCHG
?POOL:	.DATA.L	_nlMatrixStack
}

Sint32 nlPopMatrix( Sint32 num )
{
	return nlPopMatrix_asm( num );
}

/* pushes the current matrix, and loads another unless it is 0 */
#pragma inline_asm(nlPushMatrix_asm)
static NLMATRIX *nlPushMatrix_asm( NLMATRIX *m )
{
	MOV.L	?POOL,R3
	FRCHG
	FSCHG
	MOV.L	@(8,R3),R1
	MOV.L	@R3,R2
	MOV	R1,R7
	ADD	#64,R1
	FMOV	DR14,@-R1
	EXTS.W	R2,R6
	FMOV	DR12,@-R1
	SWAP.W	R2,R2
	FMOV	DR10,@-R1
	EXTS.W	R2,R2
	FMOV	DR8,@-R1
	CMP/GT	R6,R2
	FMOV	DR6,@-R1
	MOVT	R0
	FMOV	DR4,@-R1
	ADD	#1,R6
	FMOV	DR2,@-R1
	ADD	#64,R7
	FMOV	DR0,@-R1
	BF/S	?L1
	MOV.L	R7,@(8,R3)
?L1:
	TST	R4,R4
	BF/S	?L2
	MOV.W	R6,@R3
	FSCHG
	RTS
	FRCHG
?POOL:	.DATA.L	_nlMatrixStack
?L2:
	MOV	#4,R1
	PREF	@R4
	TST	R1,R4
	BT	?L3
	FSCHG
	FMOV	@R4+,DR0
	FMOV	@R4+,XD0
	FMOV	@R4+,DR2
	FMOV	@R4+,XD2
	FMOV	@R4+,DR4
	FMOV	@R4+,XD4
	FMOV	@R4+,DR6
	FMOV	@R4+,XD6
	FMOV	@R4+,DR8
	FMOV	@R4+,XD8
	FMOV	@R4+,DR10
	FMOV	@R4+,XD10
	FMOV	@R4+,DR12
	FMOV	@R4+,XD12
	FMOV	@R4+,DR14
	FMOV	@R4+,XD14
	RTS
	FRCHG
?L3:
	FMOV	@R4+,DR0
	FMOV	@R4+,DR2
	FMOV	@R4+,DR4
	FMOV	@R4+,DR6
	FMOV	@R4+,DR8
	FMOV	@R4+,DR10
	FMOV	@R4+,DR12
	FMOV	@R4+,DR14
	FSCHG
	RTS
	FRCHG
}

NLMATRIX *nlPushMatrix( NLMATRIX *m )
{
	return nlPushMatrix_asm( m );
}

NLMATRIX *nlPushUnitMatrix( void )
{
	NLMATRIX	*ret;

	ret = nlPushMatrix( 0 );
	nlUnitMatrix();
	return ret;
}
