// SPDX-License-Identifier: GPL-3.0-or-later
/*
 * Test the presence of RVA23 by reading the vector length and
 * the minimum positive normals provided by the Zfa extension.
 */

#include <stdbool.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

/**
 * get_vlenb() - get the vector length in bits
 *
 * Return:	vector length
 */
static unsigned int get_vlenb(void)
{
	unsigned int vlenb;

	__asm__ volatile (
		"csrr %0, vlenb"
		: "=r"(vlenb)
	);

	return 8 * vlenb;
}

bool dev_kvm_exists_and_is_device(void) {
    struct stat st;

    if (stat("/dev/kvm", &st) != 0) {
        return false;
    }

    /* Character device node */
    return S_ISCHR(st.st_mode);
}

int main()
{
	printf("Check KVM\n=========\n\n");

	if (dev_kvm_exists_and_is_device())
		printf("KVM device is available\n");
	else
		printf("KVM device is missing\n");

	return 0;
}
